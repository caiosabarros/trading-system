#pragma once

#include "common/types.h"

namespace Exchange {
  struct MEClientResponse;
  struct MEMarketUpdate;
}

namespace Trading {
  class MarketOrderBook;

  // Only the matching derived class can construct this CRTP base.
  template<typename Derived>
  class Strategy {
    friend Derived;
    Strategy() = default;
    Strategy(const Strategy &) = delete;
    Strategy &operator=(const Strategy &) = delete;

  protected:
    ~Strategy() = default;

  public:
    void dispatchBook(Common::TickerId ticker, Common::Price price, Common::Side side, MarketOrderBook *book) noexcept {
      static_cast<Derived &>(*this).onOrderBookUpdate(ticker, price, side, book);
    }

    void dispatchTrade(const Exchange::MEMarketUpdate *trade, MarketOrderBook *book) noexcept {
      static_cast<Derived &>(*this).onTradeUpdate(trade, book);
    }

    void dispatchOrder(const Exchange::MEClientResponse *response) noexcept {
      static_cast<Derived &>(*this).onOrderUpdate(response);
    }
  };
}
