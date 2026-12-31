#pragma once

namespace Common {
  /// Read from the TSC register and return a uint64_t value to represent elapsed CPU clock cycles.
  inline auto rdtsc() noexcept {
    // read the lower and higher 32-bits that make up the final rdtsc value
    unsigned int lo, hi;
    // __asm__ tells the compiler that what follows it is an assembly instruction
    // __volatile__ instruction exists to prevent the compiler from optimizing the instructions so that it is executed as is to make sure we read the TSC register every time this is called.
    __asm__ __volatile__ ("rdtsc" : "=a" (lo), "=d" (hi));
    return ((uint64_t) hi << 32) | lo;
  }
}

/// Start latency measurement using rdtsc(). Creates a variable called TAG in the local scope.
/// this macro simply creates a variable with the name provided and saves the rdtsc() value in it
#define START_MEASURE(TAG) const auto TAG = Common::rdtsc()

// TODO: a preference on the book's part was to leave the START_MEASURE and END_MEASURE macros without a semicolon ;

/// End latency measurement using rdtsc(). Expects a variable called TAG to already exist in the local scope.
#define END_MEASURE(TAG, LOGGER)                                                              \
      do {                                                                                    \
        const auto end = Common::rdtsc();                                                     \
        LOGGER.log("% RDTSC "#TAG" %\n", Common::getCurrentTimeStr(&time_str_), (end - TAG)); \
      } while(false)

/// Log a current timestamp at the time this macro is invoked.
/// simply logs the current time in nanoseconds
#define TTT_MEASURE(TAG, LOGGER)                                                              \
      do {                                                                                    \
        const auto TAG = Common::getCurrentNanos();                                           \
        LOGGER.log("% TTT "#TAG" %\n", Common::getCurrentTimeStr(&time_str_), TAG);           \
      } while(false)

