#pragma once

#include <functional>
#include <map>

#include "common/thread_utils.h"
#include "common/lf_queue.h"
#include "common/macros.h"
#include "common/mcast_socket.h"

#include "exchange/market_data/market_update.h"

namespace Trading {
  class MarketDataConsumer {
  public:
    MarketDataConsumer(Common::ClientId client_id, Exchange::MEMarketUpdateLFQueue *market_updates, const std::string &iface,
                       const std::string &snapshot_ip, int snapshot_port,
                       const std::string &incremental_ip, int incremental_port);

    ~MarketDataConsumer() {
      stop();

      using namespace std::literals::chrono_literals;
      std::this_thread::sleep_for(5s);
    }

    auto start() {
      run_ = true;
      ASSERT(Common::createAndStartThread(-1, "Trading/MarketDataConsumer", [this]() { run(); }) != nullptr, "Failed to start MarketData thread.");
    }

    auto stop() -> void {
      run_ = false;
    }

    // Deleted default, copy & move constructors and assignment-operators.
    MarketDataConsumer() = delete;

    MarketDataConsumer(const MarketDataConsumer &) = delete;

    MarketDataConsumer(const MarketDataConsumer &&) = delete;

    MarketDataConsumer &operator=(const MarketDataConsumer &) = delete;

    MarketDataConsumer &operator=(const MarketDataConsumer &&) = delete;

  private:
    size_t next_exp_inc_seq_num_ = 1;
    Exchange::MEMarketUpdateLFQueue *incoming_md_updates_ = nullptr;

    volatile bool run_ = false;

    std::string time_str_;
    Logger logger_;
    Common::McastSocket incremental_mcast_socket_, snapshot_mcast_socket_;

    bool in_recovery_ = false;
    const std::string iface_, snapshot_ip_;
    const int snapshot_port_;
    // Note that std::map is not efficient for a wide range of reasons – the internal data structure is Red Black Tree, which has an asymptotic insertion performance of O(log(N)) and causes dynamic memory allocations, etc. 
    // However, we make an exception in this case because snapshot recovery is expected to be extremely rare, and when the MarketDataConsumer class is recovering from the snapshot stream, 
    // trading is generally paused inside the client’s trading application since it does not have an accurate view of the state of the order book.
    // Additionally, the snapshot stream is delayed and throttled from the exchange’s side, so the snapshot synchronization process itself is not required to be low latency.
    typedef std::map<size_t, Exchange::MEMarketUpdate> QueuedMarketUpdates;
    QueuedMarketUpdates snapshot_queued_msgs_, incremental_queued_msgs_;

  private:
    auto run() noexcept -> void;

    auto recvCallback(McastSocket *socket) noexcept -> void;

    auto queueMessage(bool is_snapshot, const Exchange::MDPMarketUpdate *request);

    auto startSnapshotSync() -> void;
    auto checkSnapshotSync() -> void;
  };
}

