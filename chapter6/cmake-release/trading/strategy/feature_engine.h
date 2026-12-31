#pragma once

#include "common/macros.h"
#include "common/logging.h"

using namespace Common;

namespace Trading {
  // a constant sentinel value to represent invalid or uninitialized feature values
  constexpr auto Feature_INVALID = std::numeric_limits<double>::quiet_NaN();

  class FeatureEngine {
  public:
    FeatureEngine(Common::Logger *logger)
        : logger_(logger) {
    }

    // method to be called when there is an update to the order book
    auto onOrderBookUpdate(TickerId ticker_id, Price price, Side side, MarketOrderBook* book) noexcept -> void {
      //  represents the best bid and offer prices and quantities: BBO = Best Bid Offer
      const auto bbo = book->getBBO();
      if (bbo->bid_price_ != Price_INVALID && bbo->ask_price_ != Price_INVALID) [[likely]] {
        //  The fair market price is formulated as the book quantity weighted price, (bid_price * ask_qty + ask_price * bid_qty) / (bid_qty + ask_qty)
        // NOTE from the book: Note that this is just a single formulation for a fair market price; 
        // the important thing to remember with feature engineering is that there is no single correct formulation
        // TODO: come with a better formulation for computing the market price
        mkt_price_ = (bbo->bid_price_ * bbo->ask_qty_ + bbo->ask_price_ * bbo->bid_qty_) / static_cast<double>(bbo->bid_qty_ + bbo->ask_qty_);
      }

      logger_->log("%:% %() % ticker:% price:% side:% mkt-price:% agg-trade-ratio:%\n", __FILE__, __LINE__, __FUNCTION__,
                   Common::getCurrentTimeStr(&time_str_), ticker_id, Common::priceToString(price).c_str(),
                   Common::sideToString(side).c_str(), mkt_price_, agg_trade_qty_ratio_);
    }

    // method to be called when there is a trade event in the market data stream
    auto onTradeUpdate(const Exchange::MEMarketUpdate *market_update, MarketOrderBook* book) noexcept -> void {
      const auto bbo = book->getBBO();
      if (bbo->bid_price_ != Price_INVALID && bbo->ask_price_ != Price_INVALID) [[likely]] {
        // TODO: add your own formulations in the future
        // This formulation tries to measure how big a trade aggressor was 
        // compared to how much liquidity was available on the BBO side the aggressor trades against
        //  We are simply trying to quantify the trade pressure
        agg_trade_qty_ratio_ = static_cast<double>(market_update->qty_) / (market_update->side_ == Side::BUY ? bbo->ask_qty_ : bbo->bid_qty_);
      }

      logger_->log("%:% %() % % mkt-price:% agg-trade-ratio:%\n", __FILE__, __LINE__, __FUNCTION__,
                   Common::getCurrentTimeStr(&time_str_),
                   market_update->toString().c_str(), mkt_price_, agg_trade_qty_ratio_);
    }

    auto getMktPrice() const noexcept {
      return mkt_price_;
    }

    auto getAggTradeQtyRatio() const noexcept {
      return agg_trade_qty_ratio_;
    }

    // Deleted default, copy & move constructors and assignment-operators.
    FeatureEngine() = delete;

    FeatureEngine(const FeatureEngine &) = delete;

    FeatureEngine(const FeatureEngine &&) = delete;

    FeatureEngine &operator=(const FeatureEngine &) = delete;

    FeatureEngine &operator=(const FeatureEngine &&) = delete;

  private:
    std::string time_str_;
    Common::Logger *logger_ = nullptr;

    // one to compute and store the fair market price value, mkt_price_, 
    // and another to compute and store the aggressive trade quantity ratio feature value, agg_trade_qty_ratio_
    double mkt_price_ = Feature_INVALID, agg_trade_qty_ratio_ = Feature_INVALID;
  };
}
