#pragma once

#include <string>
#include <fstream>
#include <cstdio>

#include "macros.h"
#include "lf_queue.h"
#include "thread_utils.h"
#include "time_utils.h"

namespace Common {
  constexpr size_t LOG_QUEUE_SIZE = 8 * 1024 * 1024; // 8MB

  enum class LogType : int8_t {
    CHAR = 0,
    INTEGER = 1,
    LONG_INTEGER = 2,
    LONG_LONG_INTEGER = 3,
    UNSIGNED_INTEGER = 4,
    UNSIGNED_LONG_INTEGER = 5,
    UNSIGNED_LONG_LONG_INTEGER = 6,
    FLOAT = 7,
    DOUBLE = 8
  };

  // This structure contains a member of type LogType to specify the type of value it holds. The other member in this 
  // structure is a union of the different possible primitive types
  // example: {LogType::CHAR, {.c = 'A'}} -> type and actual value.
  struct LogElement {
    LogType type_ = LogType::CHAR;
    // std::variant has worse runtime performance; hence, we choose to move forward with the old-style union
    union { // union doesn't allocate a memory space for each of its members like Struct; it only allocates for the biggest one
      char c;
      int i;
      long l;
      long long ll;
      unsigned u;
      unsigned long ul;
      unsigned long long ull;
      float f;
      double d;
    } u_;
  };

  class Logger final {
  public:
    // the flushQueue could have been defined outside of the logger class, but it would need:
    // - to receive arguments, as the parameters in the class are private
    // - have the private parameters be made public
    auto flushQueue() noexcept {
      while (running_) {
            // this condition ensure that consumer will not do anything before the producer writes,
            // as queue.size() will be 0. Next also increments only when something is written by the producer.
            // overloading happens at compile time, whereas branching happens at runtime.
        for (auto next = queue_.getNextToRead(); queue_.size() && next; next = queue_.getNextToRead()) {
          switch (next->type_) {
            case LogType::CHAR:
              file_ << next->u_.c; // this is where the character is written to the file
              break;
            case LogType::INTEGER:
              file_ << next->u_.i;
              break;
            case LogType::LONG_INTEGER:
              file_ << next->u_.l;
              break;
            case LogType::LONG_LONG_INTEGER:
              file_ << next->u_.ll;
              break;
            case LogType::UNSIGNED_INTEGER:
              file_ << next->u_.u;
              break;
            case LogType::UNSIGNED_LONG_INTEGER:
              file_ << next->u_.ul;
              break;
            case LogType::UNSIGNED_LONG_LONG_INTEGER:
              file_ << next->u_.ull;
              break;
            case LogType::FLOAT:
              file_ << next->u_.f;
              break;
            case LogType::DOUBLE:
              file_ << next->u_.d;
              break;
          }
          queue_.updateReadIndex();
        }
  // it writes to file everything that was accumulated in the buffer, as ofstream:: somehow accumulates in the buffer before
  // sending it to disk
        file_.flush();

  // Why does it wait for 10ms?
  /*
    1. To stop burning 100% of a CPU core: flushQueue() runs inside an infinite while (running_) loop (logging.h:52). Without
    sleep_for(10ms), once the queue is empty it would spin millions of times per second calling getNextToRead() and file_.flush(),
    wasting a whole CPU core and stealing resources from your actual trading threads.
    2. To batch disk writes: Sleeping 10ms lets new log entries accumulate in queue_ for 10 milliseconds so logger_thread_ drains
    and flushes them to disk in batches (at most 100 flushes/sec), rather than hammering the disk on every single character—while
    still feeling instant to a human reading the log file.
  */
        using namespace std::literals::chrono_literals;
        std::this_thread::sleep_for(10ms);
      }
    }

    // this opens a file, creates a thread, runs the consumer logging thread (reads from the lfq and adds data onto the file)
    // and cleans any cache
    explicit Logger(const std::string &file_name)
        : file_name_(file_name), queue_(LOG_QUEUE_SIZE) {
      file_.open(file_name);
      ASSERT(file_.is_open(), "Could not open log file:" + file_name);                    // this thread will empty the queue 
                                                                                          // of log data and write the data to the file
                       // anonymous fn: this = Logger class & flushQueue is called
      logger_thread_ = createAndStartThread(-1, "Common/Logger " + file_name_, [this]() { flushQueue(); });
      ASSERT(logger_thread_ != nullptr, "Failed to start Logger thread.");
    }

    /*
    Notes on flushQueue():
  In thread_example.cpp:21 (dummyFn) and lf_queue_example.cpp:40 (consumeFunction), those are standalone functions, so
  func(args...) works directly.
  • By contrast, flushQueue() is a member function inside class Logger (logging.h:46-51). A member function cannot run on its
  own—it needs a Logger instance (this) so it knows which queue_, file_, and running_ belong to it.
  • If you tried passing flushQueue directly to createAndStartThread, it wouldn't compile because func() in thread_utils.h has no
  Logger object to call it on.
  • Wrapping it in [this]() { flushQueue(); } (logging.h:104) packages the this pointer together with the call this->flushQueue()
  into a normal 0-argument callable (func()) that createAndStartThread can execute directly on the new thread.
    */

    // Destructor is called when the lifetime of Logger() class ends
    ~Logger() {
      std::string time_str;
      std::cerr << Common::getCurrentTimeStr(&time_str) << " Flushing and closing Logger for " << file_name_ << std::endl;

      // it waits until the queue is empty because producer is faster than consumer. This is hit as soon as main returns 0.
      while (queue_.size()) {
        using namespace std::literals::chrono_literals;
        std::this_thread::sleep_for(1s);
      }
      running_ = false; // since queue is empty, flushQueue won't be running
      logger_thread_->join(); // wait for it to finish - 10sec, flush?

      file_.close(); // file is closed
      std::cerr << Common::getCurrentTimeStr(&time_str) << " Logger for " << file_name_ << " exiting." << std::endl;
    }

    /// This technique of the same function name, but different argument types is called **function overloading**
    /// It's a fast alternative to if/else branching.
    /// Also, only the args in the logger.log will use this overloading. String-only logs will always default to the ::CHAR type.
    auto pushValue(const LogElement &log_element) noexcept {
      *(queue_.getNextToWriteTo()) = log_element; // copies raw bytes into RAM
      queue_.updateWriteIndex();
    }

    auto pushValue(const char value) noexcept {
      pushValue(LogElement{LogType::CHAR, {.c = value}});
    }

    auto pushValue(const int value) noexcept {
      pushValue(LogElement{LogType::INTEGER, {.i = value}});
    }

    auto pushValue(const long value) noexcept {
      pushValue(LogElement{LogType::LONG_INTEGER, {.l = value}});
    }

    auto pushValue(const long long value) noexcept {
      pushValue(LogElement{LogType::LONG_LONG_INTEGER, {.ll = value}});
    }

    auto pushValue(const unsigned value) noexcept {
      pushValue(LogElement{LogType::UNSIGNED_INTEGER, {.u = value}});
    }

    auto pushValue(const unsigned long value) noexcept {
      pushValue(LogElement{LogType::UNSIGNED_LONG_INTEGER, {.ul = value}});
    }

    auto pushValue(const unsigned long long value) noexcept {
      pushValue(LogElement{LogType::UNSIGNED_LONG_LONG_INTEGER, {.ull = value}});
    }

    auto pushValue(const float value) noexcept {
      pushValue(LogElement{LogType::FLOAT, {.f = value}});
    }

    auto pushValue(const double value) noexcept {
      pushValue(LogElement{LogType::DOUBLE, {.d = value}});
    }

    auto pushValue(const char *value) noexcept {
      while (*value) {
        pushValue(*value);
        ++value;
      }
    }

    // accepts a C++ std::string (by const reference to avoid copying it)
    auto pushValue(const std::string &value) noexcept {
      pushValue(value.c_str());
    }

    // if log fn receives not only string, but also % with interpolated arguments
    template<typename T, typename... A>
    auto log(const char *s, const T &value, A... args) noexcept { // const char *s is a pointer to a string
      while (*s) { // actual character
        if (*s == '%') {
          if (*(s + 1) == '%') [[unlikely]] { // to allow %% -> % escape character.
            ++s; // inscrease the pointer, ignoring the escape character
          } else {
            pushValue(value); // replace % with the value specified in the arguments.
            log(s + 1, args...); // the % was dropped, and a pointer for the rest of the string (s+1) is called with the args argument
         // the value argument will be first argument in args and the rest will continue in args - until recursion consumes them all.
            return;
          }
        }
  // same as pushValue(*s), then s = s+1
        pushValue(*s++); // dereference it, then increase the ptr s = s + 1 -> operator-precedence rule: *(s++) before (*s)++.
      }
      FATAL("extra arguments provided to log()");
    }

    // note that this is overloading not specialization. gcc does not allow inline specializations.
    // ptr to first letter's memory address; as a string is a contiguous array, string is found by just going to the next memory slot (++s)
    auto log(const char *s) noexcept {
      while (*s) {
        if (*s == '%') {
          if (*(s + 1) == '%') [[unlikely]] { // to allow %% -> % escape character.
            ++s;
          } else {
            FATAL("missing arguments to log()");
          }
        }
        pushValue(*s++);
      }
    }


  Logger() = delete;
  Logger(const Logger &) = delete;
  Logger(const Logger &&) = delete;
  Logger &operator=(const Logger &) = delete;
  Logger &operator=(const Logger &&) = delete;

  private:
    const std::string file_name_; // file name
    // ofstream uses UTF-8 by default. An alternative library (std::ios::binary) could have been chosen
    // but it would make all the logs come out in gibberish. Choosing an UTF-8 library has the latency cost of
    // converting each char into its ASCII type in the consumer thread (when 'file_ <<' is done). However, the data is human-readable. 
    /*
  This is how all of the function overloading loops would have been saved
        file_.open(file_name, std::ios::binary); //
        file_.write(reinterpret_cast<const char *>(next), sizeof(LogElement));

  Although the binary output could have been decoded by an external application later, the mapping between binary and meaning
  would still need to happen somehow.
    */
    std::ofstream file_;


    LFQueue<LogElement> queue_; // lock-free queue that is shared between main and logging thread
    std::atomic<bool> running_ = {true}; // swith on and off - this is atomic because both the main and the logger_thread read it.
    // if it weren't atomic, the compiler might interpret the while(running_) loop as while(true), as the logger_thread doesn't
    // update running_ and the default value is a true.
    std::thread *logger_thread_ = nullptr;
  };

}
