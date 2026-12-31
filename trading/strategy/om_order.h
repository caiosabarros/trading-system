#pragma once

#include <array>
#include <sstream>
#include "common/types.h"

using namespace Common;

namespace Trading {
  // track the state of a strategy order (OMOrder) in the order manager
  enum class OMOrderState : int8_t {
    INVALID = 0,
    PENDING_NEW = 1, // a new order has been sent out by OrderManager but it has not been accepted by the electronic trading exchange yet
    LIVE = 2, //  a response from the exchange to signify acceptance, the order goes from PENDING_NEW to LIVE
    PENDING_CANCEL = 3, //  a cancellation for an order has been sent to the exchange but has not been processed by the exchange or the response has not been received back
    DEAD = 4 // it has either not been sent yet or fully executed or successfully cancelled
  };

  // enumerations into strings for logging purposes
  inline auto OMOrderStateToString(OMOrderState side) -> std::string {
    switch (side) {
      case OMOrderState::PENDING_NEW:
        return "PENDING_NEW";
      case OMOrderState::LIVE:
        return "LIVE";
      case OMOrderState::PENDING_CANCEL:
        return "PENDING_CANCEL";
      case OMOrderState::DEAD:
        return "DEAD";
      case OMOrderState::INVALID:
        return "INVALID";
    }

    return "UNKNOWN";
  }

  struct OMOrder {
    // which trading instrument this order is for
    TickerId ticker_id_ = TickerId_INVALID;
    // unique order ID that’s been assigned to this order objec
    OrderId order_id_ = OrderId_INVALID;
    Side side_ = Side::INVALID;
    Price price_ = Price_INVALID;
    // live or requested Qty 
    Qty qty_ = Qty_INVALID;
    OMOrderState order_state_ = OMOrderState::INVALID;

    // logging purposes
    auto toString() const {
      std::stringstream ss;
      ss << "OMOrder" << "["
         << "tid:" << tickerIdToString(ticker_id_) << " "
         << "oid:" << orderIdToString(order_id_) << " "
         << "side:" << sideToString(side_) << " "
         << "price:" << priceToString(price_) << " "
         << "qty:" << qtyToString(qty_) << " "
         << "state:" << OMOrderStateToString(order_state_) << "]";

      return ss.str();
    }
  };

  // it represents a std::array of OMOrder objects and indicate that the capacity of this array is large enough to hold an entry for the buy side and another for the sell side
  typedef std::array<OMOrder, sideToIndex(Side::MAX) + 1> OMOrderSideHashMap;
  // another std::array of this OMOrderSideHashMap object that’s large enough to hold all trading instruments
  typedef std::array<OMOrderSideHashMap, ME_MAX_TICKERS> OMOrderTickerSideHashMap;
}
