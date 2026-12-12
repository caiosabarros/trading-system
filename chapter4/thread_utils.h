#pragma once

#include <thread>
#include <iostream>
#include <unistd.h>
#include <atomic>

namespace Common {

    /// Set affinity for current thread to be pinned to the provided core_id.
    inline auto setThreadCore(int core_id) noexcept {
      cpu_set_t cpuset;

      CPU_ZERO(&cpuset);
      CPU_SET(core_id, &cpuset);

      return (pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &cpuset) == 0);
    }

  /// A thread depends on std::thread. It executes a fn by creating a new thread by using a lambda std::thread that accepts a fn
  /// and executes it parallely independent of the main thread after conditionally setting its affinity to a core.
  /// The sleep for 1 sec at the end is crucial so that this thread has time to consume the stack before main continue (maybe executing another thread).
  /// Removing 1 sec yielded logs like `Set affinity for main waiting`, which can be split into: 'Set affinity for' (custom thread) 'main waiting' (main thread)
  /// The stdout was shared because the different threads were using the same stdout in the process. Also, some garbage confusion happened (Set affinity for -259, for example)
  /// Simply because although there are three stacks (main, t1, t2), createAndStartThread is called by the same thread: main. T1 and T2 have their own stacks, but refer to the variables
  /// coming from main because they are initialized by reference [&]. Had they been initialized by copy [=], the thread would have created its own copy of all stack variables in the main thread.
  /// Although this is costly, as it's done before trading begins, it wouldn't be a problem. It seems the author wanted to teach perfect forwarding for some reason.
  template<typename T, typename... A>
  inline auto createAndStartThread(
    int core_id, // thread identifier
    const std::string name, // constant to prevent copy
    T &&func, // double && == forwarding reference == keep every incoming var exactly as it is - no copies, no data loss
    A &&... args
  ) noexcept {
    // the below std::thread is what starts a new thread with the tmpl fn being executed right there (after affinity is set)
    // main does NOT execute these lines below or wait for them - this thread is executed asynchronously (in parallel)
    auto t = new std::thread([&]() { // this is a lambda fn -> [&]() { ... }, which receives a fn and executes it within it.
      if (core_id >= 0) {
        if (!setThreadCore(core_id)) {
          std::cerr << "Failed to set affinity for " << name << " " << pthread_self() << " to " << core_id << std::endl;
          exit(EXIT_FAILURE);
        }
        // if affinity is not set, exit will happen. This allows for no affinity printing happening is core_id < 0
        std::cerr << "Set affinity for " << name << " " << pthread_self() << " to " << core_id << std::endl;
      }

      std::forward<T>(func)((std::forward<A>(args))...);
            // ^                          ^ -> these are the parenthesis invoking the fn call on the spot.
    });

  // std::this_thread::sleep_for(1s) pauses main (thread_utils.h:41): Because line 41 is outside the std::thread lambda,
    // std::this_thread refers to the calling thread (main). It forces main to freeze for 1 full second before createAndStartThread even returns t1.
        using namespace std::literals::chrono_literals;
  std::this_thread::sleep_for(1s); // keep stack references alive, as thread consumes them

  return t;

  }
}
