#pragma once

#include <sstream>

#include "common/types.h"
#include "common/lf_queue.h"

using namespace Common;

/*
  Check comments in client_request.h to understand pack directives and its use cases.
*/
namespace Exchange {
#pragma pack(push, 1)
  enum class ClientResponseType : uint8_t {
    INVALID = 0,
    ACCEPTED = 1,
    CANCELED = 2,
    FILLED = 3,
    CANCEL_REJECTED = 4
  };

  /*
  A ClientResponseType type_ variable to represent the type of the client response.
  A client_id_ variable of type ClientId to represent which market participant the response message is meant for.
  The ticker_id_ variable of type TickerId to represent the trading instrument of this response.
  A client_order_id_ variable that identifies OrderId of the order this response message affects. This OrderId is the one that the client sent in the original MEClientRequest message for the order.
  A market_order_id_ variable, also of type OrderId, but this one identifies this order in the public market data stream. This OrderId is unique across all market participants, since it is possible for different market participants to send orders with the same client_order_id_ value. Even in those cases, two orders with the same client_order_id_ will have different market_order_id_ values in their responses. This market_order_id_ value is also used when generating market updates for this order.
  A side_ variable of type Side to represent the side of this order response.
  Price of this client response update and whether it is accepted, canceled or executed.
  An exec_qty_ variable of type Qty, which is only used in the event of an order execution. This variable is used to hold how much quantity was executed in this MEClientResponse message. This value is not cumulative, meaning that when an order gets partially executed multiple times, a MEClientResponse message is generated for each individual execution and only contains the quantity executed in that particular execution, not across all of them.
  A leaves_qty_ variable, also of type Qty, which represents how much of the original order’s quantity is still live in the matching engine’s order book. This is used to communicate the size of this specific order in the book, which is still active for further possible executions.
  */

  inline std::string clientResponseTypeToString(ClientResponseType type) {
    switch (type) {
      case ClientResponseType::ACCEPTED:
        return "ACCEPTED";
      case ClientResponseType::CANCELED:
        return "CANCELED";
      case ClientResponseType::FILLED:
        return "FILLED";
      case ClientResponseType::CANCEL_REJECTED:
        return "CANCEL_REJECTED";
      case ClientResponseType::INVALID:
        return "INVALID";
    }
    return "UNKNOWN";
  }

  struct MEClientResponse {
    ClientResponseType type_ = ClientResponseType::INVALID;
    ClientId client_id_ = ClientId_INVALID;
    TickerId ticker_id_ = TickerId_INVALID;
    OrderId client_order_id_ = OrderId_INVALID;
    OrderId market_order_id_ = OrderId_INVALID;
    Side side_ = Side::INVALID;
    Price price_ = Price_INVALID;
    Qty exec_qty_ = Qty_INVALID;
    Qty leaves_qty_ = Qty_INVALID;

    auto toString() const {
      std::stringstream ss;
      ss << "MEClientResponse"
         << " ["
         << "type:" << clientResponseTypeToString(type_)
         << " client:" << clientIdToString(client_id_)
         << " ticker:" << tickerIdToString(ticker_id_)
         << " coid:" << orderIdToString(client_order_id_)
         << " moid:" << orderIdToString(market_order_id_)
         << " side:" << sideToString(side_)
         << " exec_qty:" << qtyToString(exec_qty_)
         << " leaves_qty:" << qtyToString(leaves_qty_)
         << " price:" << priceToString(price_)
         << "]";
      return ss.str();
    }
  };

#pragma pack(pop)
  // a lock-free queue of the structure
  typedef LFQueue<MEClientResponse> ClientResponseLFQueue;
}
