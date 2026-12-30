#pragma once

#include <functional>

#include "market_data/snapshot_synthesizer.h"

namespace Exchange {
  class MarketDataPublisher {
  public:
    /*
      Network interface and two sets of IPs and ports – one for the incremental market data stream and one for the snapshot market data stream.
    */
    MarketDataPublisher(MEMarketUpdateLFQueue *market_updates, const std::string &iface,
                        const std::string &snapshot_ip, int snapshot_port,
                        const std::string &incremental_ip, int incremental_port);

    /*
      Stop the running MarketDataPublisher thread, then waits a short amount of time
      to let the thread finish any pending tasks and deletes the SnapshotSynthesizer object.
    */
    ~MarketDataPublisher() {
      stop();

      using namespace std::literals::chrono_literals;
      std::this_thread::sleep_for(5s);

      delete snapshot_synthesizer_;
      snapshot_synthesizer_ = nullptr;
    }

    /*
      First, it sets the run_ flag to true, then creates and launches a new thread and
      assigns the run() method to that thread,
      which will be our main run loop for the MarketDataPublisher component. It also calls the start() method on the
      SnapshotSynthesizer object so that the SnapshotSynthesizer thread can also be launched
    */
    auto start() {
      run_ = true;

      ASSERT(Common::createAndStartThread(-1, "Exchange/MarketDataPublisher", [this]() { run(); }) != nullptr, "Failed to start MarketData thread.");

      snapshot_synthesizer_->start();
    }

    auto stop() -> void {
      run_ = false;

      snapshot_synthesizer_->stop();
    }

    auto run() noexcept -> void;

    // Deleted default, copy & move constructors and assignment-operators.
    MarketDataPublisher() = delete;

    MarketDataPublisher(const MarketDataPublisher &) = delete;

    MarketDataPublisher(const MarketDataPublisher &&) = delete;

    MarketDataPublisher &operator=(const MarketDataPublisher &) = delete;

    MarketDataPublisher &operator=(const MarketDataPublisher &&) = delete;

  private:
    // sequence number to set on the next outgoing incremental market data message.
    size_t next_inc_seq_num_ = 1;

    // This LFQueue is how the matching engine sends the MEMarketUpdate messages that the market data publisher then publishes over UDP.
    MEMarketUpdateLFQueue *outgoing_md_updates_ = nullptr;

    // responsible for generating a snapshot of the limit order book from the updates that the matching engine provides and periodically publishing a snapshot of the full order book on the snapshot multicast stream.
    // queue used by the market data publisher thread to publish MDPMarketUpdate messages that it sends on the incremental stream to the SnapshotSynthesizer component.
    /*
      NOTE: Necessary since SnapshotSynthesizer runs on a different thread than MarketDataPublisher,
      which is primarily so that the snapshot synthesis and publishing process do not
      slow down the latency-sensitive MarketDataPublisher component.
    */
    MDPMarketUpdateLFQueue snapshot_md_updates_;

    /*
      AUTHOR: Since it is accessed from different threads, like the run_ variable in the OrderServer class, it is also marked as volatile.
      TODO: Check whether atomic isn't better here - volatile seems to be an older approach for x64_86 machines
    */
    volatile bool run_ = false;

    std::string time_str_;
    Logger logger_;

    // an McastSocket to be used to publish UDP messages on the incremental multicast stream.
    Common::McastSocket incremental_socket_;

    SnapshotSynthesizer *snapshot_synthesizer_ = nullptr;
  };
}
