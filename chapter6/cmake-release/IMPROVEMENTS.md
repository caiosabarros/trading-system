# Improvements

## Latency

### Release Build

- [ ] Remove the calls to ASSERT() from the release binaries
to remove the extra if condition this macro introduces in our code base wherever it gets used
However, this can be dangerous since we might allow exceptional conditions through. 
The optimal middle ground is to remove the use of this macro only from the critical code path wherever it is safe to do so

- [ ] Reduce logging in the release build. Logging is not free, so we should try to reduce logging on the critical path for release builds as much as possible
Additionally, it is not wise to eliminate all logging since it makes troubleshooting difficult, if not impossible.

- [ ] The most common method to perform optimizations, as we suggested here, that only apply to release builds is to define the NDEBUG (No Debug) preprocessor flag and check for its existence in our code base. 
If the flag is defined, we build a release build and skip non-essential code such as asserts and logging.

- [ ] Whether the actual entries being logged can be output in a more optimal method.

- [ ] Our system, for example, has only four cores. In practice, however, each of the following **performance-critical threads** would be assigned a CPU core all to themselves.

- [ ] Note one additional detail: for this setup to be as optimized as possible, we need to make sure that the Linux process scheduler does not assign any OS processes to the CPU cores being used by the critical threads. 
This is achieved on Linux using the isolcpus kernel parameter, which we will not discuss in detail here. The isolcpus parameter tells the process scheduler which cores to ignore when deciding where to schedule a process.

- [ ] Logging optimization: One option here is to introduce a new enumeration value to the LogType enumeration. 
Let’s call it STRING. We’ll update the LogElement type to have a fixed-size char* array of some size, as shown. We are vague on the size of this array on purpose since this is pseudo-code.
Then, finally, update Logger::pushValue(const char *value) and Logger::flushQueue() to copy and write the strings in blocks of characters rather than a single character at a time.

```c++
  enum class LogType : int8_t {
    ...
    DOUBLE = 8,
    STRING = 9
  };
```

```c++
    auto pushValue(const char *value) noexcept {
      while (*value) {
        pushValue(*value);
        ++value;
      }
    }
```

- [ ] Calling functions through these objects is slower than directly calling functions, and these incur similar costs as virtual functions. This mechanism of calling methods using the std::function<> objects can be replaced with templates. 
Calling a function through a function pointer has a larger overhead than directly calling the function.
1. prevents a lot of compiler optimizations since these cannot be inlined at compile time.
2. if the pointer changes, then the compiler cannot predict which function will be called and cannot pre-fetch the instructions and data
3. should be used only if necessary since there is potential for misuse and extra overhead of a few clock cycles compared to direct inlined functions
4. std::bind is another construct to be very careful about when using and should also only be used if absolutely necessary
5. If std::function must be used, try to see whether you can use a lambda expression instead of std::bind since that is typically a few clock cycles faster to invoke
6. For primitive types, passing parameters by value is super-efficient. For composite types that are function parameters, the preferred way of passing them would be const references. The constness means that the object cannot be modified and allows the compiler to apply optimizations based on that and the reference allows the compiler to possibly inline the object itself.
7. Calling functions through these objects is slower than directly calling functions, and these incur similar costs as virtual functions. This mechanism of calling methods using the std::function<> objects can be replaced with templates. To refresh your memory on the drawbacks of calling functions indirectly, please revisit the chapter Exploring C++ Concepts from a Low-Latency Application’s Perspective, specifically the Avoiding function pointers sub-section of the Calling functions efficiently section. 
Additionally, revisit the Using compile-time polymorphism section in the same chapter, reviewing the discussion on the Curiously Recurring Template Pattern (CRTP), to see an example of how to do this. 
For the sake of brevity, we will not discuss the details of how to replace the std::function<> instances in our code base, but we encourage those who are interested to attempt that improvement.
Bellow is how the approach is:
```c++
#include <cstdio>

class RuntimeExample {
public:
  virtual void placeOrder() {
    printf("RuntimeExample::placeOrder()\n");
  }
};

class SpecificRuntimeExample : public RuntimeExample {
public:
  void placeOrder() override {
    printf("SpecificRuntimeExample::placeOrder()\n");
  }
};

template<typename actual_type>
class CRTPExample {
public:
  void placeOrder() {
    static_cast<actual_type *>(this)->actualPlaceOrder();
  }

  void actualPlaceOrder() {
    printf("CRTPExample::actualPlaceOrder()\n");
  }
};

class SpecificCRTPExample : public CRTPExample<SpecificCRTPExample> {
public:
  void actualPlaceOrder() {
    printf("SpecificCRTPExample::actualPlaceOrder()\n");
  }
};

int main(int, char **) {
  RuntimeExample *runtime_example = new SpecificRuntimeExample();
  runtime_example->placeOrder();

  CRTPExample <SpecificCRTPExample> crtp_example;
  crtp_example.placeOrder();

  return 0;
}
```

## Production

1. Growing containers dynamically
Limits of mempool or lfqueue: in practice, that still leaves us open to the possibility that under some circumstances, we might exceed these limits and get in trouble.
One option would be to fail/exit if we encounter a scenario where LFQueue is full or MemPool is out of memory. 
Another option would be to fall back to dynamic memory allocation or a secondary inefficient container for this unlikely event; that is, we will be inefficient and slow in this extremely rare case that we run out of memory or space in our containers, but we will continue to function until it is resolved. 
Yet another option is to make these containers flexible where they can be grown if needed even though the task of growing these containers when needed will be extremely slow, since in practice we do not expect to encounter that condition.

2. Growing and enhancing hash maps
In this book, we used std::array in many contexts as a hash map by assuming a safe upper bound. For instance, by assuming that valid TickerId values fall in the range of 0 and ME_MAX_TICKERS, we used std::array instances of size ME_MAX_TICKERS as hash maps with TickerId keys. 
This design will not scale up elegantly.
There are several different hash map implementations available – std::unordered_map, absl::flat_hash_map, boost:: hash maps, emhash7::HashMap, folly::AtomicHashmap, robin_hood::unordered_map, tsl::hopscotch_map, and many more.
Additionally, it is common to optimize and tweak these containers so that they perform best under our specific use cases.

This is how the enhancement in the hash maps was implemented throughout the application for a benchmark to happen:
```
Growing and enhancing the hash maps
In this book, we used std::array in many contexts as a hash map by assuming a safe upper bound. For instance, by assuming that valid TickerId values fall in the range of 0 and ME_MAX_TICKERS, we used std::array instances of size ME_MAX_TICKERS as hash maps with TickerId keys. A similar design was used for containers such as TradeEngineCfgHashMap, OrderHashMap, ClientOrderHashMap, OrdersAtPriceHashMap, OrderBookHashMap, MarketOrderBookHashMap, and OMOrderTickerSideHashMap. While in practice, some of these can continue to exist, that is, valid and reasonable upper bounds can be decided and used, for some of these, this design will not scale up elegantly.

There are several different hash map implementations available – std::unordered_map, absl::flat_hash_map, boost:: hash maps, emhash7::HashMap, folly::AtomicHashmap, robin_hood::unordered_map, tsl::hopscotch_map, and many more. Additionally, it is common to optimize and tweak these containers so that they perform best under our specific use cases. We’ll leave those of you who are interested with the task of exploring these and deciding which ones can replace the std::array-based hash maps in our system.

For the sake of demonstrating an example, we will replace the std::array-based hash maps in the limit order book that the matching engine builds and maintains (MEOrderBook) with std::unordered_map hash maps. We will then benchmark the two implementations to see how much of a difference it makes. Following the same pattern as we used in the benchmarking we performed earlier in this chapter, we will introduce a new MEOrderBook class, UnorderedMapMEOrderBook, where the only difference is the use of the std::unordered_map containers instead of the std::array containers. All the source code for this new class is available in the Chapter12/exchange/matcher/unordered_map_me_order_book.h and Chapter12/exchange/matcher/unordered_map_me_order_book.cpp source files. For the sake of brevity, we will not repeat the entire class implementation here, but we will discuss the important changes. The first important and obvious change is the inclusion of the unordered_map header file in the unordered_map_me_order_book.h header file:

#include <unordered_map>
We change the cid_oid_to_order_ data member to be std::unordered_map<ClientId, std::unordered_map<OrderId, MEOrder *>> instead of ClientOrderHashMap, which is a typedef for std::array<OrderHashMap, ME_MAX_NUM_CLIENTS>. This data member is a hash map from ClientId to OrderId to MEOrder objects. Remember that ClientOrderHashMap is actually a hash map of hash maps, that is, a std::array whose elements are also std::array objects. The other data member we change is the price_orders_at_price_ member, which we change to std::unordered_map<Price, MEOrdersAtPrice *> instead of the OrdersAtPriceHashMap type. This data member is a hash map from Price to MEOrdersAtPrice objects. If you have forgotten what MEOrder and MEOrdersAtPrice are, please revisit the Designing the exchange order book sub-section in the Defining the operations and interactions in our matching engine section of the chapter Building the C++ Matching Engine. These changes are shown here:

namespace Exchange {
  class UnorderedMapMEOrderBook final {
  private:
    ...
    std::unordered_map<ClientId, std::
      unordered_map<OrderId, MEOrder *>> cid_oid_to_order_;
    std::unordered_map<Price, MEOrdersAtPrice *>
      price_orders_at_price_;
    ...
  };
}
We will need to remove the following lines from the destructor since the fill() method does not apply to std::unordered_map objects:

  MEOrderBook::~MEOrderBook() {
    …
    for (auto &itr: cid_oid_to_order_) {
      itr.fill(nullptr);
    }
  }
In terms of accessing these modified containers, we replace the calls to the std::array::at() method for cid_oid_to_order_ and price_orders_at_price_ with the std::unordered_map::operator[] method. These changes for cid_oid_to_order_ are shown here:

    auto removeOrder(MEOrder *order) noexcept {
      ...
      cid_oid_to_order_[order->client_id_][order->
        client_order_id_] = nullptr;
      order_pool_.deallocate(order);
    }
    auto addOrder(MEOrder *order) noexcept {
      ...
      cid_oid_to_order_[order->client_id_][order->
        client_order_id_] = order;
    }
  auto UnorderedMapMEOrderBook::cancel(ClientId client_id,
    OrderId order_id, TickerId ticker_id) noexcept -> void {
    auto is_cancelable = (client_id <
      cid_oid_to_order_.size());
    MEOrder *exchange_order = nullptr;
    if (LIKELY(is_cancelable)) {
      auto &co_itr = cid_oid_to_order_[client_id];
      exchange_order = co_itr[order_id];
      is_cancelable = (exchange_order != nullptr);
    }
    ...
  }
We need to make similar changes in spots where we access the price_orders_at_price_ container, which is shown here:

    auto getOrdersAtPrice(Price price) const noexcept ->
      MEOrdersAtPrice * {
      if(price_orders_at_price_.find(priceToIndex(price))
        == price_orders_at_price_.end())
        return nullptr;
      return price_orders_at_price_
        .at(priceToIndex(price));
    }
    auto addOrdersAtPrice(MEOrdersAtPrice
      *new_orders_at_price) noexcept {
      price_orders_at_price_
        [priceToIndex(new_orders_at_price->price_)] =
          new_orders_at_price;
      ...
    }
    auto removeOrdersAtPrice(Side side, Price price)
      noexcept {
      ...
      price_orders_at_price_[priceToIndex(price)] =
        nullptr;
      orders_at_price_pool_.deallocate(orders_at_price);
    }
Finally, we present the hash_benchmark binary to measure the performance differences because of these changes. The source code for this binary can be found in the Chapter12/benchmarks/hash_benchmark.cpp source file. First, we include the header files shown as follows and also define a global loop_count variable as we have done in our previous benchmarks:

#include "matcher/matching_engine.h"
#include "matcher/unordered_map_me_order_book.h"
static constexpr size_t loop_count = 100000;
As we have done before, we will define a benchmarkHashMap() method, which accepts a template parameter, T, to represent either MEOrderBook or UnorderedMapMEOrderBook. It also accepts a vector of Exchange::MEClientRequest messages, which will be processed in the benchmark. The actual processing is quite simple. It checks the type of MEClientRequest and then calls the add() method for ClientRequestType::NEW and the cancel() method for ClientRequestType::CANCEL. We use Common::rdtsc() to measure and sum up the clock cycles elapsed for each of these calls and then return the average at the end of this method:

template<typename T>
size_t benchmarkHashMap(T *order_book, const
  std::vector<Exchange::MEClientRequest>& client_requests) {
  size_t total_rdtsc = 0;
  for (size_t i = 0; i < loop_count; ++i) {
    const auto& client_request = client_requests[i];
    switch (client_request.type_) {
      case Exchange::ClientRequestType::NEW: {
        const auto start = Common::rdtsc();
        order_book->add(client_request.client_id_,
          client_request.order_id_,
            client_request.ticker_id_,
                        client_request.side_,
                          client_request.price_,
                            client_request.qty_);
        total_rdtsc += (Common::rdtsc() - start);
      }
        break;
      case Exchange::ClientRequestType::CANCEL: {
        const auto start = Common::rdtsc();
        order_book->cancel(client_request.client_id_,
          client_request.order_id_,
            client_request.ticker_id_);
        total_rdtsc += (Common::rdtsc() - start);
      }
        break;
      default:
        break;
    }
  }
  return (total_rdtsc / (loop_count * 2));
}
Now we can look at the main() method. We need Logger and a MatchingEngine object to create the MEOrderBook or UnorderedMapMEOrderBook object, but to create the MatchingEngine object, we need three lock-free queues as we have seen in the implementation of the exchange_main binary. So, we create these objects as shown here, even though we are not measuring the performance of any of these components:

int main(int, char **) {
  srand(0);
  Common::Logger logger("hash_benchmark.log");
  Exchange::ClientRequestLFQueue
    client_requests(ME_MAX_CLIENT_UPDATES);
  Exchange::ClientResponseLFQueue
    client_responses(ME_MAX_CLIENT_UPDATES);
  Exchange::MEMarketUpdateLFQueue
    market_updates(ME_MAX_MARKET_UPDATES);
  auto matching_engine = new Exchange::
    MatchingEngine(&client_requests, &client_responses,
      &market_updates);
Next, we will create a vector of 100,000 (loop_count) MEClientRequest objects, which will be composed of new order requests as well as requests to cancel these orders. We have seen similar code in the trading_main application for the random trading algorithm:

  Common::OrderId order_id = 1000;
  std::vector<Exchange::MEClientRequest>
    client_requests_vec;
  Price base_price = (rand() % 100) + 100;
  while (client_requests_vec.size() < loop_count) {
    const Price price = base_price + (rand() % 10) + 1;
    const Qty qty = 1 + (rand() % 100) + 1;
    const Side side = (rand() % 2 ? Common::Side::BUY :
      Common::Side::SELL);
    Exchange::MEClientRequest new_request
      {Exchange::ClientRequestType::NEW, 0, 0, order_id++,
        side, price, qty};
    client_requests_vec.push_back(new_request);
    const auto cxl_index = rand() %
      client_requests_vec.size();
    auto cxl_request = client_requests_vec[cxl_index];
    cxl_request.type_ =
      Exchange::ClientRequestType::CANCEL;
    client_requests_vec.push_back(cxl_request);
  }
Finally, we end the main() method by calling the benchmarkHashMap() method twice – once with an instance of MEOrderBook and once with an instance of UnorderedMapMEOrderBook, as shown:

  {
    auto me_order_book = new Exchange::MEOrderBook(0,
      &logger, matching_engine);
    const auto cycles = benchmarkHashMap(me_order_book,
      client_requests_vec);
    std::cout << "ARRAY HASHMAP " << cycles << " CLOCK
      CYCLES PER OPERATION." << std::endl;
  }
  {
    auto me_order_book = new Exchange::
      UnorderedMapMEOrderBook(0, &logger, matching_engine);
    const auto cycles = benchmarkHashMap(me_order_book,
      client_requests_vec);
    std::cout << "UNORDERED-MAP HASHMAP " << cycles << "
      CLOCK CYCLES PER OPERATION." << std::endl;
  }
  exit(EXIT_SUCCESS);
}
The process to build this application remains the same, which is by calling the scripts/build.sh script from the Chapter12 root directory. Running the application by calling the hash_benchmark binary will yield output like what is shown here, with some variance between independent runs and depending on the system:

sghosh@sghosh-ThinkPad-X1-Carbon-3rd:~/Building-Low-Latency-Applications-with-CPP/Chapter12$ ./cmake-build-release/hash_benchmark
Set core affinity for Common/Logger hash_benchmark.log 140327631447616 to -1
Set core affinity for Common/Logger exchange_matching_engine.log 140327461033536 to -1
ARRAY HASHMAP 142650 CLOCK CYCLES PER OPERATION.
UNORDERED-MAP HASHMAP 152457 CLOCK CYCLES PER OPERATION.
Based on the output of this run, it appears that switching from a std::array hash map implementation to a std::unordered_map hash map implementation adds an approximate 6 to 7% extra overhead to the MEOrderBook add() and cancel() performance.
```

### Authentication

Our electronic trading exchange right now has no concept of user authentication and is missing a lot of error checking and handling. 
By this, we mean that it does not check whether clients log in with the correct credentials and are authorized to trade the instruments they try to trade. 
Additionally, if the ClientId and TCPSocket instances do not match or there is a sequence number gap in the ClientRequest messages that a client sends, we quietly ignore it in Exchange::OrderServer.

### Modify Messages in The Order Protocol

Our current order protocol for ClientRequest messages only supports ClientRequestType::NEW and ClientRequestType::CANCEL requests. 
An enhancement to this protocol would be to add a ClientRequestType::MODIFY message type so that client trading systems can modify their order’s price or quantity attributes. 
We would need to update the OrderServer, MatchingEngine, MEOrderBook, and other components on the exchange’s side and update the OrderGateway, OrderManager, MarketMaker, TradeEngine, and other components on the trading client’s side.

### Adding risk metrics to RiskManager
In the chapter Designing Our Trading Ecosystem, in the Understanding the risk management systems section, we described a couple of different risk metrics. RiskManager was built only with a small subset of those risk metrics and can be enhanced by adding additional risk measures, as described in that section.

### Enhancing OrderManager
OrderManager was built extremely simply – it supports a maximum of one active order on each side, that is, at most one buy order and one sell order. Obviously, this is an extremely simplified version and OrderManager can be enhanced to support much more complex order management.

### Enriching FeatureEngine
FeatureEngine was set up with two hardcoded features built into it. It can be enriched a lot to support complex configurations of features, a library of diverse types of features, complex interactions between these features, and so on.

### Enhancing the trading algorithms
LiquidityTaker and MarketMaker in this book were also extremely simple representations of realistic trading strategies. These can be enhanced/improved in many ways – improvements in terms of feature compositions, order management, efficient execution, and so on.


