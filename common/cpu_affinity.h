#pragma once

#include <charconv>
#include <cstdlib>
#include <sched.h>
#include <string_view>

#include "macros.h"

namespace Common {
// The workstation launcher chooses a logical CPU from its original allowed set.
// Absence preserves the scheduler policy inherited by ordinary launches.
inline int configuredCpu(const char *variable) {
  const char *value = std::getenv(variable);
  if (!value)
    return -1;

  const std::string_view text(value);
  const auto end = value + text.size();
  int cpu = -1;
  const auto [next, error] = std::from_chars(value, end, cpu);
  if (error != std::errc{} || next != end || cpu < 0 || cpu >= CPU_SETSIZE)
    FATAL(std::string("Invalid logical CPU in ") + variable);
  return cpu;
}
}  // namespace Common
