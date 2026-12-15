#pragma once

#include <sstream>

#include "common/lf_queue.h"
#include "common/types.h"

using namespace Common;

namespace Exchange {
enum class ClientRequestType : uint8_t {
  INVALID = 0,
  NEW = 1,
  CANCEL = 2
};

inline std::string clientRequestTypeToString(ClientRequestType type) {
  switch (type) {
    case ClientRequestType::NEW:
      return "NEW";
    case ClientRequestType::CANCEL:
      return "CANCEL";
    case ClientRequestType::INVALID:
      return "INVALID";
  }
  return "UNKNOWN";
}

// Directive to make sure these structures are packed and do not contain any extra padding.
// This is important because these will be sent and received over a network as flat binary structures in later chapters.
#pragma pack(push, 1)

/*
Contains information for a single order request from the trading participant to the exchange.
Note that this is the internal representation that the matching engine uses, not necessarily the exact format that the client sends.
*/
struct MEClientRequest {
  ClientRequestType type_ = ClientRequestType::INVALID;

  ClientId client_id_ = ClientId_INVALID;
  TickerId ticker_id_ = TickerId_INVALID;
  OrderId order_id_ = OrderId_INVALID;
  Side side_ = Side::INVALID;
  Price price_ = Price_INVALID;
  Qty qty_ = Qty_INVALID;

  auto toString() const {
    std::stringstream ss;
    ss << "MEClientRequest"
       << " ["
       << "type:" << clientRequestTypeToString(type_)
       << " client:" << clientIdToString(client_id_)
       << " ticker:" << tickerIdToString(ticker_id_)
       << " oid:" << orderIdToString(order_id_)
       << " side:" << sideToString(side_)
       << " qty:" << qtyToString(qty_)
       << " price:" << priceToString(price_)
       << "]";
    return ss.str();
  }
};

// format that the market participants need to use when sending order requests to the exchange order gateway server
struct OMClientRequest {
  size_t seq_num_ = 0; // to make sure that the exchange and client’s order gateway components are in sync with each other
  MEClientRequest me_client_request_;

  auto toString() const {
    std::stringstream ss;
    ss << "OMClientRequest"
       << " ["
       << "seq:" << seq_num_
       << " " << me_client_request_.toString()
       << "]";
    return ss.str();
  }
};

/*
Directive pack(pop) simply restores the alignment setting to the default – that is, not tightly packed (which we had set by specifying the #pragma pack(push, 1) directive).
This is because we only want to tightly pack the structures that will be sent over a network and no others
*/
#pragma pack(pop)

// the lock-free queue of these structure
typedef LFQueue<MEClientRequest> ClientRequestLFQueue;
}  // namespace Exchange
