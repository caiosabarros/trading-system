# Chapter 6 trading simulator

## Run locally

From a Linux terminal with Bash, CMake 3.20 or newer, Ninja, and a C++20 compiler installed, run

```bash
cd ~/cplusplus/chapter6/cmake-release
bash scripts/run_local.sh
```

The script builds both Release binaries with up to four parallel jobs, starts the exchange, and waits for the order server before launching client 5 (`RANDOM`). Allow about 75 seconds once the binaries are built. The script stops the exchange automatically and checks that all nine component logs contain data.

The client sends 500 new orders and 500 cancellation requests across eight instruments. Since it is the only client, any fills come from matching its own orders. This setup leaves `MAKER` and `TAKER` disabled.

## Tested machine

| Resource | Configuration |
| --- | --- |
| Processor | AMD Ryzen 3 7335U with Radeon Graphics |
| Physical cores | 4 |
| Hardware threads per core | 2 |
| Logical CPUs | 8 |
| RAM available to Linux | 7.2 GiB total |
| CPU affinity | Unpinned, scheduled by Linux |

The exchange uses 10 threads and the client uses 8. Only four exchange workers and three client workers are CPU-intensive. The main and logging threads spend much of their time sleeping, so the 18 threads can share the eight logical CPUs. Running one client keeps the number of busy workers at seven.

## Inspect the latest run

Each run creates a new directory under `logs/` and prints its path. It contains five exchange logs, four client logs, and two console logs. From the same directory where you ran the script, use

```bash
run_dir=$(ls -td logs/run-*/ | head -n 1)
ls -lh "$run_dir"

# Private fill reports received by client 5
grep 'type:FILLED' "${run_dir}trading_order_gateway_5.log" | head -20

# Public trades published by the exchange
grep 'type:TRADE' "${run_dir}exchange_market_data_publisher.log" | head -20
```

One trade generates a fill report for each side. In this single-client run, both reports go to client 5.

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

## Ninja
the choice of Ninja is completely arbitrary; we do not depend on anything that is Ninja-specific for our system to build and run

## Running

The random trading algorithm instance exists to simulate all trades made by the rest of the market participants for any reason. We do this because, in our ecosystem, we only run five trading clients (due to limited resources on our workstation). However, we encourage those interested among you with access to a lot more CPU resources to run as many trading clients as the system can handle. Remember that, in practice, the market is composed of orders and trades from thousands of market participants (if not more).
```shell
$ ./cmake-build-release/trading_main  1 MAKER 100 0.6 150 300 -100 60 0.6 150 300 -100 150 0.5 250 600 -100 200 0.4 500 3000 -100 1000 0.9 5000 4000 -100 300 0.8 1500 3000 -100 50 0.7 150 300 -100 100 0.3 250 300 -100 &
```

One other important note is that the exchange_main application has 10 threads, and each trading_main application has 8 threads. The Logger threads, which are many of these threads (five for exchange_main and four for trading_main), as well as the thread for the main() method (one each for exchange_main and trading_main), are not CPU-intensive and sleep for most of their runtime. The optimal setup would need a lot of cores for the entire ecosystem, which is common for production trading servers used for electronic trading. On these production-grade trading servers, we would be able to assign a CPU core to each of the remaining critical threads (four for exchange_main and three for trading_main). Since we are not sure which server we run on, we intentionally avoid setting affinity on those threads. If CPU and/or memory resources are limited on your system, our advice would be to reduce the number of trading clients launched in the run_clients.sh script.

## TODO
Run the trading engine and the trading exchange in different computers - 
exchange on Google Cloud, for example, trading engine locally.

