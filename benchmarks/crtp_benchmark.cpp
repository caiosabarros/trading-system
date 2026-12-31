#include <array>
#include <chrono>
#include <cstdint>
#include <functional>
#include <iomanip>
#include <iostream>
#include <type_traits>

#include "exchange/order_server/client_response.h"
#include "trading/strategy/strategy.h"

namespace {
using Response = Exchange::MEClientResponse;
using Batch = std::array<Response, 512>;
constexpr int repeats = 8192;

// A cheap, order-dependent handler keeps each result observable without formatting or I/O.
struct Probe final : Trading::Strategy<Probe> {
  std::uint64_t checksum = 0;

  void onOrderUpdate(const Response *response) noexcept {
    checksum = (checksum << 1) + checksum + response->client_order_id_;
  }
};

static_assert(!std::is_default_constructible_v<Trading::Strategy<Probe>>);
static_assert(!std::is_copy_constructible_v<Trading::Strategy<Probe>>);

// Keep the timed loop separate from construction of the type-erased wrapper.
template<typename Callback>
[[gnu::noinline]] double measure(const Batch &batch, Probe &probe, const Callback &callback) {
  probe.checksum = 0;
  const auto start = std::chrono::steady_clock::now();
  for (int i = 0; i < repeats; ++i) {
    for (const auto &response : batch)
      callback(&response);
  }
  // Require the final state before reading the clock, even for a fully inlined callback.
  asm volatile("" : : "r"(probe.checksum) : "memory");
  const auto elapsed = std::chrono::steady_clock::now() - start;
  return std::chrono::duration<double, std::nano>(elapsed).count() / (batch.size() * repeats);
}
}  // namespace

int main() {
  Batch batch{};
  for (std::size_t i = 0; i < batch.size(); ++i)
    batch[i].client_order_id_ = 5000 + i;

  Probe control, candidate;
  std::function<void(const Response *)> erased = [&control](const Response *r) { control.onOrderUpdate(r); };
  Trading::Strategy<Probe> &strategy = candidate;
  auto direct = [&strategy](const Response *r) { strategy.dispatchOrder(r); };
  std::cout << "pair,first,calls,function_ns,crtp_ns,checksum\n" << std::fixed << std::setprecision(6);
  for (int pair = 0; pair <= 10; ++pair) {
    double a, b;
    if (pair % 2) {
      a = measure(batch, control, erased);
      b = measure(batch, candidate, direct);
    } else {
      b = measure(batch, candidate, direct);
      a = measure(batch, control, erased);
    }
    if (!control.checksum || control.checksum != candidate.checksum) {
      std::cerr << "Callback checksum mismatch or empty output\n";
      return 1;
    }
    if (pair)
      std::cout << pair << ',' << (pair % 2 ? 'A' : 'B') << ',' << batch.size() * repeats
                << ',' << a << ',' << b << ',' << control.checksum << '\n';
  }
}
