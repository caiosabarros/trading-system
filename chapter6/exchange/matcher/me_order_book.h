#pragma once

#include "common/types.h"
#include "common/mem_pool.h"
#include "common/logging.h"
#include "order_server/client_response.h"
#include "market_data/market_update.h"

#include "me_order.h"

using namespace Common;

namespace Exchange {
  class MatchingEngine;

  class MEOrderBook final {
  public:
    explicit MEOrderBook(TickerId ticker_id, Logger *logger, MatchingEngine *matching_engine);

    ~MEOrderBook();

    auto add(ClientId client_id, OrderId client_order_id, TickerId ticker_id, Side side, Price price, Qty qty) noexcept -> void;

    auto cancel(ClientId client_id, OrderId order_id, TickerId ticker_id) noexcept -> void;

    auto toString(bool detailed, bool validity_check) const -> std::string;

    // Deleted default, copy & move constructors and assignment-operators.
    MEOrderBook() = delete;

    MEOrderBook(const MEOrderBook &) = delete;

    MEOrderBook(const MEOrderBook &&) = delete;

    MEOrderBook &operator=(const MEOrderBook &) = delete;

    MEOrderBook &operator=(const MEOrderBook &&) = delete;

  private:
    TickerId ticker_id_ = TickerId_INVALID;

    // pointer variable to the MatchingEngine parent for the order book to publish order responses and market data updates to.
    MatchingEngine *matching_engine_ = nullptr;

    // track the OrderHashMap objects by their ClientId key. As a reminder, OrderHashMap tracks the MEOrder objects by their OrderId keys.
    // client id -> order id -> me order
    ClientOrderHashMap cid_oid_to_order_;

    // storage - no system calls to find a spot in memory - O(1) storage speed
    MemPool<MEOrdersAtPrice> orders_at_price_pool_;
    // head of the doubly linked list of bids
    MEOrdersAtPrice *bids_by_price_ = nullptr;
    // head of the doubly linked list of asks
    MEOrdersAtPrice *asks_by_price_ = nullptr;
    // track the MEOrdersAtPrice objects for the price levels, using the price of the level as a key into the map - speed of indexing O(1)
    OrdersAtPriceHashMap price_orders_at_price_;
    // mem_pool: MEOrder objects are created from and returned to without incurring dynamic memory allocations
    MemPool<MEOrder> order_pool_;

    MEClientResponse client_response_;
    MEMarketUpdate market_update_;

    OrderId next_market_order_id_ = 1;

    std::string time_str_;
    Logger *logger_ = nullptr;

  private:
    // it returns the next_market_order_id_ value and increments it the next time this method is called
    auto generateNewMarketOrderId() noexcept -> OrderId {
      return next_market_order_id_++;
    }

    /*
  It checks whether a uint64_t falls within 256 price levels
    */
    auto priceToIndex(Price price) const noexcept {
      return (price % ME_MAX_PRICE_LEVELS);
    }

    /*
  It acts as a mapping. Each price_orders_at_price contains 256 price levels. Each level has its own set of orders.
    */
    auto getOrdersAtPrice(Price price) const noexcept -> MEOrdersAtPrice * {
      return price_orders_at_price_.at(priceToIndex(price));
    }

    auto addOrdersAtPrice(MEOrdersAtPrice *new_orders_at_price) noexcept {
      // it finds the index in the hashmap, then it assigns the new order to that index - no overwrite, as this is called from `addOrder()`
      // the order is already in the mem pool at this point, but it's saved in the hash map for indexing speed purposes
      price_orders_at_price_.at(priceToIndex(new_orders_at_price->price_)) = new_orders_at_price;

      // it checks where the pointers to those sides are - buy and sell side orders
      const auto best_orders_by_price = (new_orders_at_price->side_ == Side::BUY ? bids_by_price_ : asks_by_price_);
      // if the return ptr is nullptr, which means this is the first order to be added
      if (!best_orders_by_price) [[unlikely]] {
  // the order's side ptr is assigned to be the order's ptr
        (new_orders_at_price->side_ == Side::BUY ? bids_by_price_ : asks_by_price_) = new_orders_at_price;
  // circular linking
  new_orders_at_price->prev_entry_ = new_orders_at_price->next_entry_ = new_orders_at_price;
      } else {
  // scenario where there are other orders in already
        auto target = best_orders_by_price;
  // biggest buy comes first AND smallest seller comes later
        bool add_after = ((new_orders_at_price->side_ == Side::SELL && new_orders_at_price->price_ > target->price_) ||
                          (new_orders_at_price->side_ == Side::BUY && new_orders_at_price->price_ < target->price_));
        if (add_after) {
    // find the next one to compare the new order should be compared against
          target = target->next_entry_;
    // biggest buy comes first AND smallest seller comes later
          add_after = ((new_orders_at_price->side_ == Side::SELL && new_orders_at_price->price_ > target->price_) ||
                       (new_orders_at_price->side_ == Side::BUY && new_orders_at_price->price_ < target->price_));
        }

  /*
    Loop until the spot for the order is found in the order book
  */
        while (add_after && target != best_orders_by_price) {
          add_after = ((new_orders_at_price->side_ == Side::SELL && new_orders_at_price->price_ > target->price_) ||
                       (new_orders_at_price->side_ == Side::BUY && new_orders_at_price->price_ < target->price_));
          if (add_after)
            target = target->next_entry_;
        }

        if (add_after) { // add new_orders_at_price after target.
          if (target == best_orders_by_price) {
            target = best_orders_by_price->prev_entry_;
          }
          new_orders_at_price->prev_entry_ = target;
          target->next_entry_->prev_entry_ = new_orders_at_price;
          new_orders_at_price->next_entry_ = target->next_entry_;
          target->next_entry_ = new_orders_at_price;
        } else { // add new_orders_at_price before target.

    /*
    For example, new buy order has a bigger price than current highest price. This means that the new order must become
    the target price. The following two code blocks handle that for scenarios with a big order book or an empty order book
    */
          new_orders_at_price->prev_entry_ = target->prev_entry_;
          new_orders_at_price->next_entry_ = target;
          target->prev_entry_->next_entry_ = new_orders_at_price;
          target->prev_entry_ = new_orders_at_price;

          if ((new_orders_at_price->side_ == Side::BUY && new_orders_at_price->price_ > best_orders_by_price->price_) ||
              (new_orders_at_price->side_ == Side::SELL && new_orders_at_price->price_ < best_orders_by_price->price_)) {
            target->next_entry_ = (target->next_entry_ == best_orders_by_price ? new_orders_at_price : target->next_entry_);
            (new_orders_at_price->side_ == Side::BUY ? bids_by_price_ : asks_by_price_) = new_orders_at_price;
          }
        }
      }
    }

    auto removeOrdersAtPrice(Side side, Price price) noexcept {
      const auto best_orders_by_price = (side == Side::BUY ? bids_by_price_ : asks_by_price_);
      auto orders_at_price = getOrdersAtPrice(price);

      if (orders_at_price->next_entry_ == orders_at_price) [[unlikely]] { // empty side of book.
        (side == Side::BUY ? bids_by_price_ : asks_by_price_) = nullptr;
      } else {
        // clean the middleman
        orders_at_price->prev_entry_->next_entry_ = orders_at_price->next_entry_;
        orders_at_price->next_entry_->prev_entry_ = orders_at_price->prev_entry_;

        if (orders_at_price == best_orders_by_price) {
          (side == Side::BUY ? bids_by_price_ : asks_by_price_) = orders_at_price->next_entry_;
        }

        orders_at_price->prev_entry_ = orders_at_price->next_entry_ = nullptr;
      }
      // since it removes all orders at a price, it cleans the indexing for the price
      price_orders_at_price_.at(priceToIndex(price)) = nullptr;
      // it cleans the order from storage
      orders_at_price_pool_.deallocate(orders_at_price);
    }

    auto getNextPriority(Price price) noexcept {
      const auto orders_at_price = getOrdersAtPrice(price);
      if (!orders_at_price)
        return 1lu;

      return orders_at_price->first_me_order_->prev_order_->priority_ + 1;
    }

    auto match(TickerId ticker_id, ClientId client_id, Side side, OrderId client_order_id, OrderId new_market_order_id, MEOrder* bid_itr, Qty* leaves_qty) noexcept;

    auto
    checkForMatch(ClientId client_id, OrderId client_order_id, TickerId ticker_id, Side side, Price price, Qty qty, Qty new_market_order_id) noexcept;

    auto removeOrder(MEOrder *order) noexcept {
      auto orders_at_price = getOrdersAtPrice(order->price_);

      if (order->prev_order_ == order) { // only one element.
        removeOrdersAtPrice(order->side_, order->price_);
      } else { // remove the link.
        const auto order_before = order->prev_order_;
        const auto order_after = order->next_order_;
        order_before->next_order_ = order_after;
        order_after->prev_order_ = order_before;

        if (orders_at_price->first_me_order_ == order) {
          orders_at_price->first_me_order_ = order_after;
        }
  // clean the links
        order->prev_order_ = order->next_order_ = nullptr;
      }

      // clean indexing + free storage
      cid_oid_to_order_.at(order->client_id_).at(order->client_order_id_) = nullptr;
      order_pool_.deallocate(order);
    }


    auto addOrder(MEOrder *order) noexcept {
      // it checks the orders at a specific price
      const auto orders_at_price = getOrdersAtPrice(order->price_);

      // no orders at that price
      if (!orders_at_price) {
        // circular assignment
        order->next_order_ = order->prev_order_ = order;
        // ptr to order object is returned
        auto new_orders_at_price = orders_at_price_pool_.allocate(order->side_, order->price_, order, nullptr, nullptr);
  // add to the price level
        addOrdersAtPrice(new_orders_at_price);
      } else {
  // defensive, redundant ternary check
        auto first_order = (orders_at_price ? orders_at_price->first_me_order_ : nullptr);

        first_order->prev_order_->next_order_ = order;
        order->prev_order_ = first_order->prev_order_;
        order->next_order_ = first_order;
        first_order->prev_order_ = order;
      }

      // in Solidity, tis equivalent to: `cid_oid_to_order_[order.client_id_][order.client_order_id_] = order;`
      cid_oid_to_order_.at(order->client_id_).at(order->client_order_id_) = order;
    }
  };

  typedef std::array<MEOrderBook *, ME_MAX_TICKERS> OrderBookHashMap;
}
