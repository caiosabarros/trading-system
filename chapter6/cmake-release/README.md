## Market Data Consumer

<img width="794" height="489" alt="SYSTEM1" src="https://github.com/user-attachments/assets/23b2b2cd-6f5b-4357-acdc-a7846dc798af" />

## Gateway Client

<img width="806" height="456" alt="SYSTEM" src="https://github.com/user-attachments/assets/bf667754-ea84-4041-b633-375cb5d0a914" />

## Trading

<img width="934" height="603" alt="ORDERBOOK" src="https://github.com/user-attachments/assets/db95e22a-ca7b-4d56-9083-7db64b786199" />

## TCP vs UDP

This is for:
```
   223        memcpy(socket->inbound_data_.data(), socket->inbound_data_.data() + i, socket->next_rcv_valid_index_ - i);
   224        socket->next_rcv_valid_index_ -= i;
   225      }
```

That's a very important distinction between TCP and UDP.

With TCP, if the second half of a market update is lost in transit, TCP retransmits the missing bytes and does not deliver subsequent bytes to your application ahead of them. So you won't accidentally combine halves of two different updates because of network packet loss.

But your market data consumer uses UDP multicast. UDP preserves datagram boundaries. If an IP fragment is lost, the entire UDP datagram is discarded rather than delivering half of it.

Suppose market updates 101, 102 and 103 are each sent in separate datagrams. If datagram 102 is dropped, your application receives 101 and then 103. Your code detects that sequence number gap and enters snapshot recovery.

However, the scenario you're describing could happen if the sender deliberately splits a market update across multiple UDP datagrams, or if the receiver truncates a datagram and incorrectly combines its remaining bytes with another datagram.

## BBO

Typically, BBO is used by components that need a summary of the best market prices and liquidity, instead of the full depth of the book and all the details about each order in the book. For example, a component such as the RiskManager component, which only needs to compute the open Profit and Loss (PnL) for an open position when the top-of-book prices change, does not need access to the full order book and instead can be simplified using a BBO abstraction. Other components, such as FeatureEngine, PositionKeeper, LiquidityTaker, and MarketMaker, also use the BBO abstraction where the full order book is not needed.

## Feature Values

The formulation we are using here tries to move the fair market price closer to the offer if there are more buy orders than sell orders and moves it closer to the bid if there are more sell orders than buy orders.

## TODO

Have agy go through all the history, fetch the comments and put them in the last commit on main
once all the project has been finished. The goal is for the whole system to be fully commented instead of letting
comments disappear in history - or ask GPT to make me a script for that.

Also, the README comments could all be incorporated into the code. I can
have a branch with that and without the comments - to be deterministic for other additional features.
