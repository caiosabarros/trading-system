#include <cstdlib>
#include <memory>
#include <vector>

#include "matcher/matching_engine.h"
#include "matcher/unordered_map_me_order_book.h"

namespace {
constexpr size_t batches = 5;
constexpr size_t orders_per_batch = 10000;
constexpr size_t operations = batches * orders_per_batch * 2;
static_assert(orders_per_batch < Common::ME_MAX_ORDER_IDS);

auto makeRequests() {
  std::vector<Exchange::MEClientRequest> requests;
  requests.reserve(orders_per_batch * 2);
  const Price base = 100 + std::rand() % 100;
  for (OrderId id = 1; id <= orders_per_batch; ++id) {
    const Price price = base + std::rand() % 10 + 1;
    const Qty qty = 2 + std::rand() % 100;
    const Side side = std::rand() % 2 ? Side::BUY : Side::SELL;
    requests.push_back({Exchange::ClientRequestType::NEW, 0, 0, id, side, price, qty});
    auto cancel = requests[std::rand() % requests.size()];
    cancel.type_ = Exchange::ClientRequestType::CANCEL;
    requests.push_back(cancel);
  }
  return requests;
}

template<typename Book>
uint64_t measure(Book& book, const std::vector<Exchange::MEClientRequest>& requests,
                 Common::Logger& logger, Exchange::MatchingEngine& engine) {
  uint64_t ticks = 0;
  for (const auto& request : requests) {
    // Keep asynchronous logging backpressure outside the timed interval.
    logger.waitForSpace(Common::LOG_QUEUE_SIZE / 2);
    engine.waitForLogSpace(Common::LOG_QUEUE_SIZE / 2);
    const auto start = Common::rdtsc();
    if (request.type_ == Exchange::ClientRequestType::NEW)
      book.add(request.client_id_, request.order_id_, request.ticker_id_,
               request.side_, request.price_, request.qty_);
    else
      book.cancel(request.client_id_, request.order_id_, request.ticker_id_);
    ticks += Common::rdtsc() - start;
  }
  return ticks;
}

template<typename Queue>
auto drain(Queue& queue) {
  std::vector<std::string> messages;
  messages.reserve(queue.size());
  while (auto message = queue.getNextToRead()) {
    messages.push_back(message->toString());
    queue.updateReadIndex();
  }
  return messages;
}
}

int main() {
  std::srand(0);
  Common::Logger logger("hash_benchmark.log");
  Exchange::ClientRequestLFQueue requests(ME_MAX_CLIENT_UPDATES);
  Exchange::ClientResponseLFQueue responses(ME_MAX_CLIENT_UPDATES);
  Exchange::MEMarketUpdateLFQueue updates(ME_MAX_MARKET_UPDATES);
  Exchange::MatchingEngine engine(&requests, &responses, &updates);

  uint64_t array_ticks = 0, map_ticks = 0;
  for (size_t batch = 0; batch < batches; ++batch) {
    const auto input = makeRequests();
    auto array = std::make_unique<Exchange::MEOrderBook>(0, &logger, &engine);
    array_ticks += measure(*array, input, logger, engine);
    const auto expected_responses = drain(responses);
    const auto expected_updates = drain(updates);

    Exchange::UnorderedMapMEOrderBook map(0, &logger, &engine);
    map_ticks += measure(map, input, logger, engine);
    ASSERT(expected_responses == drain(responses), "Client responses differ");
    ASSERT(expected_updates == drain(updates), "Market updates differ");
    ASSERT(array->toString(true, true) == map.toString(true, true), "Final order books differ");
  }
  std::cout << operations << " requests per book, matching responses, updates and final state.\n"
            << "Array: " << array_ticks / operations << " TSC ticks per request\n"
            << "Unordered map: " << map_ticks / operations << " TSC ticks per request\n";
}
