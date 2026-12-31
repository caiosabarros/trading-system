#pragma once

#include "common/thread_utils.h"
#include "common/macros.h"

#include "order_server/client_request.h"

namespace Exchange {
  // maximum number of simultaneously pending requests available at the network socket across all TCP connections. 
  // If the order gateway server is busy with other tasks and has not polled the TCP connections for a very short period of time, it is possible client requests arrived during that time and are queued at the network socket level.
  constexpr size_t ME_MAX_PENDING_REQUESTS = 1024;

  class FIFOSequencer {
  public:
    FIFOSequencer(ClientRequestLFQueue *client_requests, Logger *logger)
        : incoming_requests_(client_requests), logger_(logger) {
    }

    ~FIFOSequencer() {
    }

    /*
      Adding it to the end of pending_client_requests_ and incrementing the pending_size_ variable to signify that there is an additional entry that was added.
      NOTE: we only ever expect a maximum of ME_MAX_PENDING_REQUESTS at a time since we set it to a high value. 
      If this limit is not enough, we have the option of increasing the array size and possibly switching to using a MemPool of RecvTimeClientRequest objects.
    */
    auto addClientRequest(Nanos rx_time, const MEClientRequest &request) {
      if (pending_size_ >= pending_client_requests_.size()) {
        FATAL("Too many pending requests");
      }
      pending_client_requests_.at(pending_size_++) = std::move(RecvTimeClientRequest{rx_time, request});
    }

    /*
      First, it sorts all the RecvTimeClientRequest entries in the pending_client_requests_ container in ascending order of their arrival times.
      Sorting can become time consuming if the number of elements is very large, but we rarely expect that to be the case here, since the number of simultaneously pending requests is expected to be quite low
      TODO: This would be another optimization area, but we need to measure the load and performance of our system in practice before deciding how to improve this.
      Then, it writes each of the MEClientRequest entries to the incoming_requests_ LFQueue, which goes to the matching engine.
    */
    auto sequenceAndPublish() {
      if (!pending_size_) [[unlikely]]
        return;

#ifndef NDEBUG
      logger_->log("%:% %() % Processing % requests.\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str_), pending_size_);
#endif

      std::sort(pending_client_requests_.begin(), pending_client_requests_.begin() + pending_size_);

      for (size_t i = 0; i < pending_size_; ++i) {
        const auto &client_request = pending_client_requests_.at(i);

#ifndef NDEBUG
        logger_->log("%:% %() % Writing RX:% Req:% to FIFO.\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str_),
                     client_request.recv_time_, client_request.request_.toString());
#endif

        auto next_write = incoming_requests_->getNextToWriteTo();
        // push_back() is not thread-safe and it allocates memory dinamically
        *next_write = std::move(client_request.request_);
        TTT_MEASURE(T2_OrderServer_LFQueue_write, (*logger_));
        incoming_requests_->updateWriteIndex();
      }

      pending_size_ = 0;
    }

    // Deleted default, copy & move constructors and assignment-operators.
    FIFOSequencer() = delete;

    FIFOSequencer(const FIFOSequencer &) = delete;

    FIFOSequencer(const FIFOSequencer &&) = delete;

    FIFOSequencer &operator=(const FIFOSequencer &) = delete;

    FIFOSequencer &operator=(const FIFOSequencer &&) = delete;

  private:
    /*
      lock-free queue that the FIFO sequencer uses to send MEClientRequests to the matching engine
    */
    ClientRequestLFQueue *incoming_requests_ = nullptr;

    std::string time_str_;
    Logger *logger_ = nullptr;

    // This structure captures the client request as well as the time of its arrival at the order gateway server.
    struct RecvTimeClientRequest {
      Nanos recv_time_ = 0;
      MEClientRequest request_;

      /*
        We will sort these by time and then process them in order of arrival. 
        To make sorting easy, we will define a < operator, 
        which returns true if the client request on the left-hand side (LHS) was received before the client request on the right-hand side (RHS) of that operator.
      */
      auto operator<(const RecvTimeClientRequest &rhs) const {
        return (recv_time_ < rhs.recv_time_);
      }
    };

    //  If the order gateway server is busy with other tasks and has not polled the TCP connections for a very short period of time, it is possible client requests arrived during that time and are queued at the network socket level.
    std::array<RecvTimeClientRequest, ME_MAX_PENDING_REQUESTS> pending_client_requests_;
    size_t pending_size_ = 0;
  };
}
