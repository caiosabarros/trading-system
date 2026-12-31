#pragma once

#include "common/macros.h"
#include "common/logging.h"

#include "exchange/order_server/client_response.h"

#include "om_order.h"
#include "risk_manager.h"

using namespace Common;

namespace Trading {
  class TradeEngine;

  /*
  Our simplified order manager will manage OMOrder objects on the trading strategy’s behalf.
  To keep things simple, our OrderManager class will allow, at most, a single order on the buy side and a single order on the sell side.
  */
  class OrderManager {
  public:
    OrderManager(Common::Logger *logger, TradeEngine *trade_engine, RiskManager& risk_manager)
        : trade_engine_(trade_engine), risk_manager_(risk_manager), logger_(logger) {
    }

    // handle incoming order responses in the form of MEClientResponse messages.
    auto onOrderUpdate(const Exchange::MEClientResponse *client_response) noexcept -> void {
      logger_->log("%:% %() % %\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str_),
                   client_response->toString().c_str());
      auto order = &(ticker_side_order_.at(client_response->ticker_id_).at(sideToIndex(client_response->side_)));
      logger_->log("%:% %() % %\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str_),
                   order->toString().c_str());

      switch (client_response->type_) {
        // mark it as accepted and active in the market
        case Exchange::ClientResponseType::ACCEPTED: {
          order->order_state_ = OMOrderState::LIVE;
        }
          break;
        // no longer active in the market
        case Exchange::ClientResponseType::CANCELED: {
          order->order_state_ = OMOrderState::DEAD;
        }
          break;
        // denotes an execution
        case Exchange::ClientResponseType::FILLED: {
          // reflects the live quantity that still exists in the market
          order->qty_ = client_response->leaves_qty_;
          // is 0? The order was fully executed, the order is no longer active in the market
          if(!order->qty_)
            order->order_state_ = OMOrderState::DEAD;
        }
          break;
        case Exchange::ClientResponseType::CANCEL_REJECTED:
        case Exchange::ClientResponseType::INVALID: {
        }
          break;
      }
    }

    auto newOrder(OMOrder *order, TickerId ticker_id, Price price, Side side, Qty qty) noexcept -> void;
    auto cancelOrder(OMOrder *order) noexcept -> void;

    // manages a single order and either sends a new order or cancels an existing order
    // to make sure that the OMOrder object that’s passed to it is placed or replaced with the provided price, side, and qty arguments
    // this involves a combination of cancelling an existing order if it is not at the specified price and/or placing a new order with the price and qty parameters specified
    auto moveOrder(OMOrder *order, TickerId ticker_id, Price price, Side side, Qty qty) noexcept {
      switch (order->order_state_) {
        case OMOrderState::LIVE: {
          if(order->price_ != price) {
            // moveOrder() method cancels an order if the price on OMOrder does not match the price passed to the method
            START_MEASURE(Trading_OrderManager_cancelOrder);
            cancelOrder(order);
            END_MEASURE(Trading_OrderManager_cancelOrder, (*logger_));
          }
        }
          break;
        // not active in the market
        case OMOrderState::INVALID:
        case OMOrderState::DEAD: {
          if (price != Price_INVALID) [[likely]] {
            START_MEASURE(Trading_RiskManager_checkPreTradeRisk);
            const auto risk_result = risk_manager_.checkPreTradeRisk(ticker_id, side, qty);
            END_MEASURE(Trading_RiskManager_checkPreTradeRisk, (*logger_));
            if (risk_result == RiskCheckResult::ALLOWED) [[likely]] {
              START_MEASURE(Trading_OrderManager_newOrder);
              newOrder(order, ticker_id, price, side, qty);
              END_MEASURE(Trading_OrderManager_newOrder, (*logger_));
            } else
              logger_->log("%:% %() % Ticker:% Side:% Qty:% RiskCheckResult:%\n", __FILE__, __LINE__, __FUNCTION__,
                           Common::getCurrentTimeStr(&time_str_),
                           tickerIdToString(ticker_id), sideToString(side), qtyToString(qty),
                           riskCheckResultToString(risk_result));
          }
        }
          break;
        // we do nothing since we are waiting for a response from the electronic trading exchange before we can proceed
        case OMOrderState::PENDING_NEW:
        case OMOrderState::PENDING_CANCEL:
          break;
      }
    }

    // clip: the size of each order that our trading strategy can send.
    // passing a price value of Price_INVALID for bid_price or ask_price will cause the order to be cancelled
    // we support a single clip value for both the buy and sell orders, but it is easy to extend this so that we have different quantities for the buy order and the sell order
    auto moveOrders(TickerId ticker_id, Price bid_price, Price ask_price, Qty clip) noexcept {
      // it fetches the buy order (bid_order) by indexing the ticker_side_order_ container with the ticker_id value and indexing that with the sideToIndex(Side::BUY) value
      // It then calls the OrderManager::moveOrder() method on this bid_order and passes it the bid_price parameter for the price and passes it the clip parameter for the quantity. 
      auto bid_order = &(ticker_side_order_.at(ticker_id).at(sideToIndex(Side::BUY)));
      START_MEASURE(Trading_OrderManager_moveOrder_bid);
      moveOrder(bid_order, ticker_id, bid_price, Side::BUY, clip);
      END_MEASURE(Trading_OrderManager_moveOrder_bid, (*logger_));

      auto ask_order = &(ticker_side_order_.at(ticker_id).at(sideToIndex(Side::SELL)));
      START_MEASURE(Trading_OrderManager_moveOrder_ask);
      moveOrder(ask_order, ticker_id, ask_price, Side::SELL, clip);
      END_MEASURE(Trading_OrderManager_moveOrder_ask, (*logger_));
    }

    // a simple convenience function that we can use in our OrderManager implementation called getOMOrderSideHashMap(). This simply returns the OMOrderSideHashMap instance for the provided TickerId
    auto getOMOrderSideHashMap(TickerId ticker_id) const {
      return &(ticker_side_order_.at(ticker_id));
    }

    // Deleted default, copy & move constructors and assignment-operators.
    OrderManager() = delete;

    OrderManager(const OrderManager &) = delete;

    OrderManager(const OrderManager &&) = delete;

    OrderManager &operator=(const OrderManager &) = delete;

    OrderManager &operator=(const OrderManager &&) = delete;

  private:
    // This is a pointer to a TradeEngine object. We will use this to store the parent TradeEngine instance that is using this order manager.
    TradeEngine *trade_engine_ = nullptr;
    // pre-trade risk checks
    const RiskManager& risk_manager_;

    std::string time_str_;
    Common::Logger *logger_ = nullptr;

    // hold a pair (a buy and a sell) of OMOrder objects for each trading instrument.
    // used as a hash map that’s indexed first by the TickerId value of the instrument we want to send an order for and then indexed by the sideToIndex(Side::BUY) or sideToIndex(Side::SELL) values to manage the buy or sell order.
    OMOrderTickerSideHashMap ticker_side_order_;
    OrderId next_order_id_ = 1;
  };
}
