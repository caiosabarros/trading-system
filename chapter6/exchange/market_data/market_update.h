#pragma once

#include <sstream>

#include "common/types.h"

using namespace Common;

namespace Exchange {
/*
 It will be part of the message that is sent and received over the network; hence, we use the #pragma pack() directive
*/
#pragma pack(push, 1)
  enum class MarketUpdateType : uint8_t {
    INVALID = 0,
    ADD = 1,
    MODIFY = 2,
    CANCEL = 3,
    TRADE = 4
  };

  inline std::string marketUpdateTypeToString(MarketUpdateType type) {
    switch (type) {
      case MarketUpdateType::ADD:
        return "ADD";
      case MarketUpdateType::MODIFY:
        return "MODIFY";
      case MarketUpdateType::CANCEL:
        return "CANCEL";
      case MarketUpdateType::TRADE:
        return "TRADE";
      case MarketUpdateType::INVALID:
        return "INVALID";
    }
    return "UNKNOWN";
  }

/*
  The type_ variable of MarketUpdateType to represent the type of the market update.
  An order_id_ variable of type OrderId to represent the specific order in the limit order book for which this order update is applicable.
  A ticker_id_ variable of type TickerId to represent the trading instrument that this update applies to.
  A Side variable to represent the side of this order.
  A Price variable for the exact price of the order in this market order update.
  A priority_ field of type Priority, which, as we discussed before, will be used to specify the exact position of this order in the FIFO queue. We build a FIFO queue of all orders at the same price. This field specifies the position/location of this order in that queue.
*/
  struct MEMarketUpdate {
    MarketUpdateType type_ = MarketUpdateType::INVALID;

    OrderId order_id_ = OrderId_INVALID;
    TickerId ticker_id_ = TickerId_INVALID;
    Side side_ = Side::INVALID;
    Price price_ = Price_INVALID;
    Qty qty_ = Qty_INVALID;
    Priority priority_ = Priority_INVALID;

    auto toString() const {
      std::stringstream ss;
      ss << "MEMarketUpdate"
         << " ["
         << " type:" << marketUpdateTypeToString(type_)
         << " ticker:" << tickerIdToString(ticker_id_)
         << " oid:" << orderIdToString(order_id_)
         << " side:" << sideToString(side_)
         << " qty:" << qtyToString(qty_)
         << " price:" << priceToString(price_)
         << " priority:" << priorityToString(priority_)
         << "]";
      return ss.str();
    }
  };

#pragma pack(pop)

  typedef Common::LFQueue<Exchange::MEMarketUpdate> MEMarketUpdateLFQueue;
}
