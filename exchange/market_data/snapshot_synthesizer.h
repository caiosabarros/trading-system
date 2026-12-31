#pragma once

#include "common/types.h"
#include "common/thread_utils.h"
#include "common/lf_queue.h"
#include "common/macros.h"
#include "common/mcast_socket.h"
#include "common/mem_pool.h"
#include "common/logging.h"

#include "market_data/market_update.h"
#include "matcher/me_order.h"

using namespace Common;

namespace Exchange {
  class SnapshotSynthesizer {
  public:
    SnapshotSynthesizer(MDPMarketUpdateLFQueue *market_updates, const std::string &iface,
                        const std::string &snapshot_ip, int snapshot_port);

    ~SnapshotSynthesizer();

    auto start() -> void;

    auto stop() -> void;

    auto addToSnapshot(const MDPMarketUpdate *market_update);

    auto publishSnapshot();

    auto run() -> void;

    // Deleted default, copy & move constructors and assignment-operators.
    SnapshotSynthesizer() = delete;

    SnapshotSynthesizer(const SnapshotSynthesizer &) = delete;

    SnapshotSynthesizer(const SnapshotSynthesizer &&) = delete;

    SnapshotSynthesizer &operator=(const SnapshotSynthesizer &) = delete;

    SnapshotSynthesizer &operator=(const SnapshotSynthesizer &&) = delete;

  private:
    // what MarketDataPublisher uses to publish incremental MDPMarketUpdates to this component
    MDPMarketUpdateLFQueue *snapshot_md_updates_ = nullptr;

    Logger logger_;

    // marked volatile since it will be accessed from multiple threads
    // TODO: check whether atomic isn't better here
    volatile bool run_ = false;

    std::string time_str_;

    // an McastSocket to be used to publish snapshot market data updates to the snapshot multicast stream
    McastSocket snapshot_socket_;

    // a std::array of size ME_MAX_TICKERS to represent the snapshot of the book for each trading instrument
    // Each element of this array is a std::array of MEMarketUpdate pointers and
    // a maximum size of ME_MAX_ORDER_IDS to represent a hash map from OrderId to the
    // order corresponding to that OrderId.
    // We use the first std::array as a hash map from TickerId to the snapshot of the limit order book
    // The second std::array is also a hash map from OrderId to the order information.
    std::array<std::array<MEMarketUpdate *, ME_MAX_ORDER_IDS>, ME_MAX_TICKERS> ticker_orders_;

    // track the sequence number on the last incremental MDPMarketUpdate it has received
    size_t last_inc_seq_num_ = 0;

    // track when the last snapshot was published over UDP
    // since this component will only periodically publish the full snapshot of all the books
    Nanos last_snapshot_time_ = 0;

    // memory pool we will use to allocate and deallocate MEMarketUpdate objects
    // from as we update the order book snapshot in the ticker_orders_ container
    MemPool<MEMarketUpdate> order_pool_;
  };
}
