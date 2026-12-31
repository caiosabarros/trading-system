# C++20 electronic trading system

The exchange matches orders and publishes incremental updates and snapshots. The trading client consumes market data, tracks positions and risk, and sends orders through its gateway.

| Directory | Contents |
| --- | --- |
| [exchange](exchange/) | Matching engine, order server, and market data publisher |
| [trading](trading/) | Market data consumer, order gateway, and strategies |
| [common](common/) | Shared protocols, queues, memory pools, logging, and sockets |
| [benchmarks](benchmarks/) | Logger and memory pool benchmarks |
| [examples](examples/) | Standalone C++ exercises using the shared library |
| [docs](docs/) | Design history, implementation notes, and earlier experiments |
| [scripts](scripts/) | Build, simulation, and reporting tools |
| [notebooks](notebooks/) and [reports](reports/) | Latency analysis and a sample report |

Run commands from the repository root. For a build without starting the simulator, use

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_EXAMPLES=ON
cmake --build build -j4
```

The optional examples build alongside the simulator. Run the benchmarks with `./build/benchmarks/logger_benchmark` or `./build/benchmarks/release_benchmark`.

## Compare order book implementations

From the repository root, build just the hash benchmark and run it in a fresh log directory.

```bash
cmake -S . -B cmake-build-release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build cmake-build-release --target hash_benchmark -j4
mkdir -p logs
run_dir=$(mktemp -d "$PWD/logs/hash-XXXXXXXX")
(cd "$run_dir" && ../../cmake-build-release/benchmarks/hash_benchmark)
```

The array and `std::unordered_map` books each receive the same 50,000 new orders and 50,000 cancellation requests. Five fresh batches keep order IDs within the array bounds. After each batch the benchmark compares client responses, market updates, and the final order books. It reports average TSC ticks per request, including matching and instrumentation. The two logs can use about 250 MiB per run.

## Run locally

From a Linux terminal with Bash, CMake 3.20 or newer, Ninja, and a C++20 compiler installed, run

```bash
cd "$(git rev-parse --show-toplevel)"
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

## Generate the notebook charts

Open the HTML in `reports/` directly in a browser. Plotly is embedded, so viewing the report works offline. To regenerate it from the latest run with temporary dependencies, use

```bash
uv run --no-project --with pandas --with plotly python scripts/notebook_report.py
```

The default client is 5. To select another run or client, append the run directory and `--client 1` for client 1. The script reads the TSC frequency and ordered hop list from `notebooks/perf_analysis.ipynb`. It writes a separate HTML file per run and client.

The charts follow the notebook's percentile filtering and rolling mean. For each TTT pair, the script subtracts adjacent integer timestamps in the merged stream and keeps positive differences ending at the destination. This can include consecutive destination events, so treat these as estimates.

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
