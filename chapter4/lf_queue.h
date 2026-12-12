#pragma once

# include <iostream>
# include <vector>
# include <atomic>

# include "macros.h"

namespace Common {
  template<typename T>

  /*
    LFQueue follows a index-based, vector-managed design. Notice also that the example is based on time management (producer needs to start first, then consumer comes in - and both have specific sleep times to avoid problems)
    However, this works for ONE producer and ONE consumer. With multiple producers and consumers,
    mutexes are a must because they are not dependent on time and avoid multiple producers writing to the same index.
    Also, a mutex prevents simultaneous memory corruption (data races), and time delays cannot replace it because of OS jitter.
    Even if you add sleep_for(1s) in both threads, the Linux OS can pause one thread for a fraction of a second (OS jitter),
  causing both threads to wake up and touch the exact same memory address at the exact same nanosecond.
  */
  class LFQueue final {
  public:
    LFQueue(std::size_t num_elems) :
      store_(num_elems, T()) {
    }

    auto getNextToWriteTo() noexcept {
      return &store_[next_write_index_];
    }

    // This commit way of doing things relies on the following:
    // updateWrite is controlled by the consumer, as having more control will allow it to update (or not update) the index
    // Think of cases when only a certain byte is modified, rather than a whole new single object being overwritten, which wastes resources.
    auto updateWriteIndex() noexcept {
      // next write is always to the next (+1) within the range of vector's size.
      // it's desirable for low-latency that the vector wraps around. This ensure no new dynamic memory allocation.
      next_write_index_ = (next_write_index_ + 1) % store_.size();
      num_elements_++;
    }

    auto getNextToRead() const noexcept -> const T * {
      return (size() ? &store_[next_read_index_] : nullptr);
        }

    auto updateReadIndex() noexcept {
      next_read_index_ = (next_read_index_ + 1) % store_.size();
      ASSERT(num_elements_ != 0, "Read an invalid element in:" + std::to_string(pthread_self()));
      num_elements_--;
    }

    auto size() const noexcept {
      return num_elements_.load();
    }

    // Deleted default, copy & move constructors and assignment-operators.
    // explicitly deleted to ensure they are not accidentally called without the developer's knowledge.
    LFQueue() = delete;

    LFQueue(const LFQueue &) = delete;

    LFQueue(const LFQueue &&) = delete;

    LFQueue &operator=(const LFQueue &) = delete;

    LFQueue &operator=(const LFQueue &&) = delete;

  private:
    std::vector<T> store_;

    // These need to be the std::atomic<> type, since the reading and writing operations are performed from different threads.
    std::atomic<size_t> next_write_index_ = {0};
    std::atomic<size_t> next_read_index_ = {0};

    // std::atomic<size_t> num_elements_ (lf_queue.h:65) forces the 3 steps (read -> modify -> write) into one
      // indivisible ("atomic") transaction at the hardware level so ++ and -- can never corrupt each other. 
    // Were it not for its atomicity, it two different threads try updating it (both with ++) at the same time,
    // then, instead of num_elements_ increasing by 2, it could increase only by 1 because both threads performed it concurrently.
    std::atomic<size_t> num_elements_ = {0};
  };
}


