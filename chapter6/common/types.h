#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>

#include "common/macros.h"

namespace Common {

  // We chose powers of two to enable the possibility of using shifts over multiplies when trying to compute addresses; 
  // however, the effect is negligible on modern processors, and we would not recommend worrying about this too much.
  // Nowadays, however, the using powers of 2 is still a win because:
  // Power-of-two sizes align cleanly with 64-byte CPU cache lines and 4 KB OS memory pages, preventing data structures from straddling cache boundaries.
  // AND wrapping an index around a lock-free ring buffer uses a 1-cycle bitwise AND (index & (size - 1)) instead of an integer division/modulo (index % size), which still takes 15–40+ cycles on modern CPUs.
  // (index & (size-1)) reads as "Filter index through a window of size - 1 bits so it never exceeds size - 1."
  constexpr std::size_t ME_MAX_TICKERS = 8;

  constexpr std::size_t ME_MAX_CLIENT_UPDATES = 256 * 1024;
  constexpr std::size_t ME_MAX_MARKET_UPDATES = 256 * 1024;

  constexpr std::size_t ME_MAX_NUM_CLIENTS = 256;
  constexpr std::size_t ME_MAX_ORDER_IDS = 1024 * 1024;
  constexpr std::size_t ME_MAX_PRICE_LEVELS = 256;

  using OrderId = std::uint64_t;
  constexpr auto OrderId_INVALID = std::numeric_limits<OrderId>::max();

  inline auto orderIdToString(OrderId order_id) -> std::string {
    if (order_id == OrderId_INVALID) [[unlikely]] {
      return "INVALID";
    }

    return std::to_string(order_id);
  }

  using TickerId = std::uint32_t;
  constexpr auto TickerId_INVALID = std::numeric_limits<TickerId>::max();

  inline auto tickerIdToString(TickerId ticker_id) -> std::string {
    if (ticker_id == TickerId_INVALID) [[unlikely]] {
      return "INVALID";
    }

    return std::to_string(ticker_id);
  }

  using ClientId = std::uint32_t;
  constexpr auto ClientId_INVALID = std::numeric_limits<ClientId>::max();

  inline auto clientIdToString(ClientId client_id) -> std::string {
    if (client_id == ClientId_INVALID) [[unlikely]] {
      return "INVALID";
    }

    return std::to_string(client_id);
  }

  using Price = std::int64_t;
  constexpr auto Price_INVALID = std::numeric_limits<Price>::max();

  inline auto priceToString(Price price) -> std::string {
    if (price == Price_INVALID) [[unlikely]] {
      return "INVALID";
    }

    return std::to_string(price);
  }

  using Qty = std::uint32_t;
  constexpr auto Qty_INVALID = std::numeric_limits<Qty>::max();

  inline auto qtyToString(Qty qty) -> std::string {
    if (qty == Qty_INVALID) [[unlikely]] {
      return "INVALID";
    }

    return std::to_string(qty);
  }

  using Priority = std::uint64_t;
  constexpr auto Priority_INVALID = std::numeric_limits<Priority>::max();

  inline auto priorityToString(Priority priority) -> std::string {
    if (priority == Priority_INVALID) [[unlikely]] {
      return "INVALID";
    }

    return std::to_string(priority);
  }

  enum class Side : std::int8_t {
    INVALID = 0,
    BUY = 1,
    SELL = -1
  };

  inline auto sideToString(Side side) -> std::string {
    switch (side) {
      case Side::BUY:
        return "BUY";
      case Side::SELL:
        return "SELL";
      case Side::INVALID:
        return "INVALID";
    }

    return "UNKNOWN";
  }
}
