# Chapter 6 trading simulator

## Run locally

From a Linux terminal with Bash, CMake 3.20 or newer, Ninja, and a C++20 compiler installed, run

```bash
cd ~/cplusplus/chapter6/cmake-release
bash scripts/run_local.sh
```

The script builds both Release binaries with up to four parallel jobs, starts the exchange, and waits for the order server before launching client 5 (`RANDOM`). Allow about 75 seconds once the binaries are built. The script stops the exchange automatically and checks that all nine component logs contain data.

The client sends 500 new orders and 500 cancellation requests across eight instruments. Since it is the only client, any fills come from matching its own orders. This setup leaves `MAKER` and `TAKER` disabled.

## Generate an offline HTML report

After the launcher prints `Finished`, run the following from this directory with Python 3.9 or newer. Only the Python standard library is required.

```bash
python3 scripts/report.py
```

The command prints the absolute path to `performance.html` in the latest run directory. To select a specific run, pass its directory as an argument. In WSL, use `explorer.exe logs` to browse the run folders and open the HTML in a Windows browser.

The report shows exchange activity, operation durations in RDTSC ticks, and TTT event counts over time. TTT timestamps lack per-order identifiers, so the timeline shows activity at each stage without estimating end-to-end latency. Older logs without both measurement types require a fresh run.

For a project submission, copy the HTML out of the Git-ignored `logs/` directory. Keep the original logs with the run so you can verify the checksums in the report.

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

## Chapter 11: Measurement
The first performance measurement utility we add does not directly measure the time itself but, instead, 
measures how many CPU clock cycles elapse between two spots in our code base. 
This is achieved by reading the value of the Time Stamp Counter (TSC), a 64-bit register containing the number of CPU cycles. 
We will execute an assembly instruction, rdtsc, to fetch and return this value, which returns this in the form of two 32-bit values that we will convert into a single 64-bit value. 
We can use these rdtsc values as is to measure/compare performance if we do not really care about converting them into time units. 
The other option is to convert this rdtsc value into time units, which is achieved by dividing this value by the system’s clock frequency, which is specified as the number of CPU clock cycles per second.

the CPU clock frequency comes out to be around

```shell
$ cat /proc/cpuinfo | grep MHz
```

### Adding overhead due to instrumentation
The first key point we want to make about measuring performance in practice is that it is important to consider that the measurement system itself is not zero-latency. What this means is that adding instrumentation into the path of the critical code base adds some extra latency. It is important to make sure that the instrumentation system/routine itself is extremely low-latency relative to the latency of the system it’s measuring. A hypothetical example is that if we are measuring something that takes a few microseconds, we need to make sure that the measurement routines take a few nanoseconds to not add too much overhead. One of the reasons we have the option of using rdtsc() to measure performance is that it is significantly faster than calling something such as std::chrono::system_clock::now() or clock_gettime(). That gives us the option of using rdtsc() if we are measuring a code block that has extremely low latency to add minimal overhead.

### Understanding the limitations and reliability of RDTSC
The second key point is regarding rdtsc(), which is not always very portable and can have reliability concerns depending on the platform. Another consideration with rdtsc() when converting it into time units is that CPU clock frequency can vary from core to core on a system, and using a static CPU clock frequency for the conversion is not always accurate.

## Instrumentation - Chapter 11

Exchange Side:

(Picture)

T1_OrderServer_TCP_read – the time when a client request is first read at the TCP socket in OrderServer
T2_OrderServer_LFQueue_write – the time when a client request is written to LFQueue that connects to MatchingEngine
T3_MatchingEngine_LFQueue_read – the time when MatchingEngine reads a client request from LFQueue
T4_MatchingEngine_LFQueue_write – the time when the market update is written to the LFQueue connected to MarketDataPublisher
T4t_MatchingEngine_LFQueue_write – the time when the client response is written to the LFQueue connected to OrderServer
T5_MarketDataPublisher_LFQueue_read – the time when the market update is read from LFQueue
T5t_OrderServer_LFQueue_read – the time when the client response is read from LFQueue
T6_MarketDataPublisher_UDP_write – the time when the market update is written to the UDP socket in MarketDataPublisher
T6t_OrderServer_TCP_write – the time when the client response is written to the TCP socket in OrderServer

Trading Engine Side:

(Picture)

T7_MarketDataConsumer_UDP_read – the time when a market data update is read from the UDP socket in MarketDataConsumer
T7t_OrderGateway_TCP_read – the time when a client response is read from the TCP socket in OrderGateway
T8_MarketDataConsumer_LFQueue_write – the time when a market data update is written to the LFQueue connected to TradeEngine
T8t_OrderGateway_LFQueue_write – the time when a client response is written to the LFQueue connected to TradeEngine
T9_TradeEngine_LFQueue_read – the time when a market data update is read from the LFQueue from MarketDataConsumer
T9t_TradeEngine_LFQueue_read – the time when a client response is read from the LFQueue from OrderGateway
T10_TradeEngine_LFQueue_write – the time when a client request is written to the LFQueue connected to OrderGateway
T11_OrderGateway_LFQueue_read – the time when OrderGateway reads a client request from the LFQueue from TradeEngine
T12_OrderGateway_TCP_write – the time when OrderGateway writes a client request to the TCP socket


## TODO
Run the trading engine and the trading exchange in different computers - 
exchange on Google Cloud, for example, trading engine locally.


