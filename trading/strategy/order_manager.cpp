#include "order_manager.h"
#include "trade_engine.h"

// Trading strategies that use OrderManager will not call these methods directly; 
// instead, they will have OrderManager manage the orders by calling the OrderManager::moveOrders() method.
namespace Trading {
  auto OrderManager::newOrder(OMOrder *order, TickerId ticker_id, Price price, Side side, Qty qty) noexcept -> void {
    // the next_order_id_ member variable is only used for generating new order IDs for new outgoing order requests
    const Exchange::MEClientRequest new_request{Exchange::ClientRequestType::NEW, trade_engine_->clientId(), ticker_id,
                                                next_order_id_, side, price, qty};
    trade_engine_->sendClientRequest(&new_request);

    // it will be sent out shortly but will not be active until the exchange accepts it and we receive that response
    *order = {ticker_id, next_order_id_, side, price, qty, OMOrderState::PENDING_NEW};
    // maintain uniqueness on any new orders that might be sent out later
    // TODO?  Theoretically, we could reuse the order_id_ value from the order we just cancelled on the next new order request, but that would require us to track the free order IDs, which is not too difficult either. This was just a design choice we made, but feel free to modify this scheme and track free order IDs if you wish
    ++next_order_id_;

    logger_->log("%:% %() % Sent new order % for %\n", __FILE__, __LINE__, __FUNCTION__,
                 Common::getCurrentTimeStr(&time_str_),
                 new_request.toString().c_str(), order->toString().c_str());
  }

  // lower-level method in our order manager class and will be used to send a cancel request for live orders being managed by OrderManager
  auto OrderManager::cancelOrder(OMOrder *order) noexcept -> void {
    // cancelling an existing order does not change the next_order_id_ variable
    const Exchange::MEClientRequest cancel_request{Exchange::ClientRequestType::CANCEL, trade_engine_->clientId(),
                                                   order->ticker_id_, order->order_id_, order->side_, order->price_,
                                                   order->qty_};
    trade_engine_->sendClientRequest(&cancel_request);

    order->order_state_ = OMOrderState::PENDING_CANCEL;

    logger_->log("%:% %() % Sent cancel % for %\n", __FILE__, __LINE__, __FUNCTION__,
                 Common::getCurrentTimeStr(&time_str_),
                 cancel_request.toString().c_str(), order->toString().c_str());
  }
}
