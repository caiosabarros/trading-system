#pragma once

#include "common/macros.h"
#include "common/logging.h"

#include "position_keeper.h"
#include "om_order.h"

using namespace Common;

namespace Trading {
  // forward declare the OrderManager class we built before so that 
  // we can use it without running into circular header dependency issues
  class OrderManager;

  enum class RiskCheckResult : int8_t {
    INVALID = 0, //  represents an invalid sentinel value
    ORDER_TOO_LARGE = 1, // exceed the maximum allowed order quantity limit
    POSITION_TOO_LARGE = 2, // exceed the maximum position limit that’s been configured in RiskManager, regardless of side
    LOSS_TOO_LARGE = 3, // trading strategy’s total loss (realized plus unrealized loss) is above what is allowed
    ALLOWED = 4 // all risk checks passed successfully
  };

  inline auto riskCheckResultToString(RiskCheckResult result) {
    switch (result) {
      case RiskCheckResult::INVALID:
        return "INVALID";
      case RiskCheckResult::ORDER_TOO_LARGE:
        return "ORDER_TOO_LARGE";
      case RiskCheckResult::POSITION_TOO_LARGE:
        return "POSITION_TOO_LARGE";
      case RiskCheckResult::LOSS_TOO_LARGE:
        return "LOSS_TOO_LARGE";
      case RiskCheckResult::ALLOWED:
        return "ALLOWED";
    }

    return "";
  }

  struct RiskInfo {
    // used to fetch the position and PnL information for the trading instrument
    const PositionInfo *position_info_ = nullptr;

    // hold the configured risk limits for this instrument
    RiskCfg risk_cfg_;

    // performs the actual risk checks
    auto checkPreTradeRisk(Side side, Qty qty) const noexcept {
      // check order-size
      if (qty > risk_cfg_.max_order_size_) [[unlikely]]
        return RiskCheckResult::ORDER_TOO_LARGE;
      if (std::abs(position_info_->position_ + sideToValue(side) * static_cast<int32_t>(qty)) > static_cast<int32_t>(risk_cfg_.max_position_)) [[unlikely]]
        return RiskCheckResult::POSITION_TOO_LARGE;
      if (position_info_->total_pnl_ < risk_cfg_.max_loss_) [[unlikely]]
        return RiskCheckResult::LOSS_TOO_LARGE;

      return RiskCheckResult::ALLOWED;
    }

    auto toString() const {
      std::stringstream ss;
      ss << "RiskInfo" << "["
         << "pos:" << position_info_->toString() << " "
         << risk_cfg_.toString()
         << "]";

      return ss.str();
    }
  };

  typedef std::array<RiskInfo, ME_MAX_TICKERS> TickerRiskInfoHashMap;

  class RiskManager {
  public:
    RiskManager(Common::Logger *logger, const PositionKeeper *position_keeper, const TradeEngineCfgHashMap &ticker_cfg);

    auto checkPreTradeRisk(TickerId ticker_id, Side side, Qty qty) const noexcept {
      return ticker_risk_.at(ticker_id).checkPreTradeRisk(side, qty);
    }

    // Deleted default, copy & move constructors and assignment-operators.
    RiskManager() = delete;

    RiskManager(const RiskManager &) = delete;

    RiskManager(const RiskManager &&) = delete;

    RiskManager &operator=(const RiskManager &) = delete;

    RiskManager &operator=(const RiskManager &&) = delete;

  private:
    std::string time_str_;
    Common::Logger *logger_ = nullptr;

    TickerRiskInfoHashMap ticker_risk_;
  };
}
