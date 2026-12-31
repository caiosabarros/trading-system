# CRTP for trading strategy callbacks

[Offline comparison and 43 charts](../reports/crtp-performance-run-3bM2dU8j-client-5.html) · [Full implementation patch](#full-implementation-patch) · [Run it yourself](#reproduce-the-experiment) · [Protocol](../prompts/benchmarks.md)

**CRTP cut the isolated dispatch test by 0.88 ns per call. The full application showed a smaller median improvement and mixed tail latency.** In three pairs of Release runs, the median order-response callback fell from 18,480 to 17,820 TSC ticks (about 6.17 to 5.95 µs). Its P99 rose in two pairs and fell in the third.

| Measurement | A · std::function | B · CRTP | Change |
| --- | ---: | ---: | ---: |
| Isolated handler, median of ten batch means | 1.3920 ns | 0.5167 ns | −62.9% |
| Order callback P50 | 18,480 ticks | 17,820 ticks | −3.6% |
| Order callback P95 | 82,620 ticks | 66,540 ticks | −19.5% |
| Order callback P99 | 270,780 ticks | 298,800 ticks | +10.3% |
| Book callback P50 | 14,640 ticks | 13,770 ticks | −5.9% |
| Trade callback P50 | 18,990 ticks | 18,060 ticks | −4.9% |

**Recommendation.** Keep the experiment separate until longer runs with active MAKER and TAKER clients confirm the tail behavior. The primary median improved in every pair, and the business checks passed. P99 varied too much to establish a reliable latency benefit at the tail.

The isolated loop saved less than a nanosecond per call. The observed application median moved by about 220 ns. The default handler spends microseconds formatting and queueing log messages, and even the identical exchange binaries showed timing variation. Attributing the full difference to dispatch would overstate the evidence. A useful follow-up is a longer paired replay on pinned cores with identical message streams, first with the current logging and then with the same reduced logging on both sides.

## Paired application results

Each cell gives P50 / P95 / P99 in TSC ticks. A uses `std::function`. B uses CRTP. The order shown is the execution order. Each run has 1,564 order callbacks, 766 book callbacks and 282 trade callbacks.

| Trial | Run ID | Order response | Book update | Trade |
| --- | --- | ---: | ---: | ---: |
| A1 | `run-aUzLNbyw` | 18,810 / 97,170 / 200,070 | 14,730 / 73,110 / 224,460 | 21,420 / 249,600 / 631,231 |
| B1 | `run-3bM2dU8j` | 17,610 / 66,540 / 299,730 | 13,680 / 29,790 / 169,350 | 18,060 / 211,110 / 416,731 |
| B2 | `run-Z3jO7VAC` | 18,330 / 91,050 / 298,800 | 14,010 / 36,690 / 358,470 | 18,090 / 198,195 / 547,230 |
| A2 | `run-F4NVGo82` | 18,480 / 79,320 / 270,780 | 14,580 / 40,680 / 186,361 | 18,960 / 254,760 / 530,700 |
| A3 | `run-QZNGbsJ6` | 18,480 / 82,620 / 380,070 | 14,640 / 34,320 / 214,424 | 18,990 / 185,970 / 385,229 |
| B3 | `run-yCb5ZiVV` | 17,820 / 55,140 / 227,910 | 13,770 / 28,860 / 240,765 | 17,910 / 155,670 / 398,490 |


Changes compare B to A in each pair, even when B ran first. Negative values mean fewer ticks.

| Pair | Order P50 | Order P95 | Order P99 | Book P50 | Trade P50 |
| --- | ---: | ---: | ---: | ---: | ---: |
| 1 | -6.4% | -31.5% | +49.8% | -7.1% | -15.7% |
| 2 | -0.8% | +14.8% | +10.3% | -3.9% | -4.6% |
| 3 | -3.6% | -33.3% | -40.0% | -5.9% | -5.7% |

<details>
<summary>Unfiltered results for all 24 functions</summary>

N gives the per-run count or range. Each time is the median of three per-run nearest-rank percentiles, in ticks. A → B compares the two versions. The percentage uses those medians. Batch sizes can affect socket sample counts.

| Function | N | P50 A → B | Δ P50 | P95 A → B | Δ P95 | P99 A → B | Δ P99 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `Trading_TradeEngine_algoOnOrderUpdate_` | 1564 | 18,480 → 17,820 | -3.6% | 82,620 → 66,540 | -19.5% | 270,780 → 298,800 | +10.3% |
| `Trading_TradeEngine_algoOnOrderBookUpdate_` | 766 | 14,640 → 13,770 | -5.9% | 40,680 → 29,790 | -26.8% | 214,424 → 240,765 | +12.3% |
| `Trading_TradeEngine_algoOnTradeUpdate_` | 282 | 18,990 → 18,060 | -4.9% | 249,600 → 198,195 | -20.6% | 530,700 → 416,731 | -21.5% |
| `Exchange_FIFOSequencer_addClientRequest` | 1000 | 720 → 690 | -4.2% | 1,470 → 1,260 | -14.3% | 1,950 → 1,590 | -18.5% |
| `Exchange_FIFOSequencer_sequenceAndPublish` | 1000 | 49,380 → 49,650 | +0.5% | 61,380 → 107,790 | +75.6% | 133,290 → 222,420 | +66.9% |
| `Exchange_MEOrderBook_add` | 500 | 443,400 → 504,480 | +13.8% | 2,828,174 → 2,904,241 | +2.7% | 4,752,076 → 4,854,540 | +2.2% |
| `Exchange_MEOrderBook_addOrder` | 369 | 2,250 → 2,310 | +2.7% | 3,750 → 3,720 | -0.8% | 66,240 → 4,470 | -93.3% |
| `Exchange_MEOrderBook_cancel` | 500 | 65,310 → 69,180 | +5.9% | 529,651 → 547,350 | +3.3% | 1,000,364 → 942,600 | -5.8% |
| `Exchange_MEOrderBook_checkForMatch` | 500 | 2,640 → 2,850 | +8.0% | 2,586,571 → 2,547,209 | -1.5% | 4,242,420 → 4,316,130 | +1.7% |
| `Exchange_MEOrderBook_match` | 282 | 799,680 → 768,479 | -3.9% | 1,707,270 → 1,886,520 | +10.5% | 3,805,860 → 3,814,140 | +0.2% |
| `Exchange_MEOrderBook_removeOrder` | 272 | 4,140 → 5,070 | +22.5% | 5,850 → 7,230 | +23.6% | 11,010 → 15,780 | +43.3% |
| `Exchange_MatchingEngine_processClientRequest` | 1000 | 267,870 → 269,130 | +0.5% | 2,344,260 → 2,342,131 | -0.1% | 4,351,229 → 4,291,050 | -1.4% |
| `Exchange_McastSocket_send` | 1048 | 1,050 → 1,500 | +42.9% | 2,010 → 2,670 | +32.8% | 2,730 → 3,180 | +16.5% |
| `Exchange_TCPSocket_send` | 1564 | 330 → 450 | +36.4% | 810 → 930 | +14.8% | 1,200 → 1,440 | +20.0% |
| `Trading_FeatureEngine_onOrderBookUpdate` | 766 | 16,980 → 17,850 | +5.1% | 64,920 → 39,120 | -39.7% | 233,730 → 214,410 | -8.3% |
| `Trading_FeatureEngine_onTradeUpdate` | 282 | 21,450 → 23,760 | +10.8% | 168,810 → 237,480 | +40.7% | 491,789 → 546,090 | +11.0% |
| `Trading_MarketDataConsumer_recvCallback` | 697–726 | 150,600 → 149,670 | -0.6% | 1,164,151 → 1,066,080 | -8.4% | 2,048,701 → 2,370,240 | +15.7% |
| `Trading_MarketOrderBook_addOrder` | 369 | 2,580 → 2,730 | +5.8% | 4,530 → 4,500 | -0.7% | 5,730 → 5,370 | -6.3% |
| `Trading_MarketOrderBook_removeOrder` | 272 | 5,040 → 5,070 | +0.6% | 6,900 → 6,780 | -1.7% | 12,840 → 8,220 | -36.0% |
| `Trading_MarketOrderBook_updateBBO` | 766 | 90 → 90 | +0.0% | 960 → 780 | -18.8% | 1,590 → 1,470 | -7.5% |
| `Trading_OrderGateway_recvCallback` | 1057–1088 | 70,230 → 66,180 | -5.8% | 968,221 → 864,316 | -10.7% | 1,585,290 → 1,587,706 | +0.2% |
| `Trading_PositionKeeper_addFill` | 564 | 37,350 → 39,660 | +6.2% | 181,140 → 184,141 | +1.7% | 429,781 → 509,850 | +18.6% |
| `Trading_PositionKeeper_updateBBO` | 766 | 330 → 330 | +0.0% | 690 → 690 | +0.0% | 35,760 → 1,500 | -95.8% |
| `Trading_TCPSocket_send` | 1000 | 450 → 510 | +13.3% | 810 → 900 | +11.1% | 1,140 → 1,290 | +13.2% |

</details>

## Isolated dispatch cost

The `crtp_benchmark` target sends the same 512 prebuilt order responses through both paths 8,192 times, or **4,194,304 calls per side per trial**. A uses a captured lambda in `std::function`. B uses the production `Strategy<Probe>::dispatchOrder`. Both update the same unsigned, order-dependent checksum. Construction, checking and output happen outside the `steady_clock` interval. A warm-up pair preceded ten alternating pairs.

The table shows elapsed nanoseconds per call averaged over each batch. This includes the loop, field access, checksum and dispatch, with any inlining the compiler can perform. It excludes log formatting, threads and queues. Per-call tail percentiles cannot be recovered from batch means.

| Pair | First | A (ns) | B (ns) | Change |
| --- | --- | ---: | ---: | ---: |
| 1 | A | 1.6270 | 0.5154 | -68.3% |
| 2 | B | 1.3307 | 0.5160 | -61.2% |
| 3 | A | 1.3428 | 0.5235 | -61.0% |
| 4 | B | 1.4592 | 0.5174 | -64.5% |
| 5 | A | 1.5402 | 0.5077 | -67.0% |
| 6 | B | 1.3724 | 0.5297 | -61.4% |
| 7 | A | 1.4116 | 0.5095 | -63.9% |
| 8 | B | 1.3065 | 0.5229 | -60.0% |
| 9 | A | 1.5340 | 0.5067 | -67.0% |
| 10 | B | 1.3178 | 0.5265 | -60.0% |
| **Median** | | **1.3920** | **0.5167** | **-62.9%** |

Every measured pair produced checksum `14939982616435097600`. The median gap was 0.8753 ns per call.

Inspection of the Release disassembly with `objdump -Cd` confirmed an indirect call inside the `std::function` loop. GCC inlined the CRTP handler. The comparison includes optimizations that become possible when the target is visible to the compiler.

## What changed

The hypothesis was that avoiding an indirect call would reduce the median time to deliver an order response. The primary observation is `Trading_TradeEngine_algoOnOrderUpdate_`, the most frequent strategy callback in this workload. A useful application improvement should survive changes in run order, preserve the ordered messages and final state, and avoid a material increase in P99. Book and trade callbacks are secondary measures.

- **Before.** The trade engine stored three `std::function` objects. Its constructor installed logging lambdas. MAKER and TAKER replaced those with lambdas capturing their own `this`. Every callback went through the selected wrapper.
- **After.** The command line still chooses the algorithm. The engine thread enters `runWith` once with a real `MarketMaker`, `LiquidityTaker` or `DefaultStrategy`. The compiler instantiates the loop for that type. The CRTP base downcasts its reference to the concrete strategy and calls its handler, allowing inlining. There is no per-event strategy switch.
- **Object lifetime.** Each strategy derives from `Strategy<Itself>`. The base constructor is private and only the specified derived class is a friend. Copying the base is disabled. Constructing a standalone base and downcasting it to a derived object, as in the motivating example, would be undefined behavior.
- **Event routing.** The market book returns a trade or book-update event to the typed loop. A trade leaves the book unchanged. Other updates still refresh the best bid and offer before the callback. The engine preserves the order of position, feature and strategy work. TCP and multicast socket callbacks retain their own `std::function` wrappers. Risk checks, log payloads and timing tags are unchanged. The engine loop’s diagnostic label changes from `run` to `runWith` and source line numbers move.
- **Trade-offs.** Adding another strategy requires a new instantiation and recompilation. Runtime replacement of the three callbacks is gone. The previous strategy constructors and public callback members were internal to this repository, so external C++ callers would need updating. Templates can increase compile times and code size. Here GNU `size` reported 398,588 → 355,774 text bytes for `trading_main` (−10.7%). This figure covers executable sections. Resident memory was not measured. `nm -C` showed nine strategy wrapper invokers before and zero after, excluding compiler-generated clones. The exchange binaries from the shared checkout were byte-identical. Separate worktree builds can differ because source paths are embedded.

## How the measurements were collected

- **Baseline A** was local `main` at `08733ad9b46ee5fe39b90453611cd85aab717802`. GitHub main was `bd82f2598e224df01007efccf93dd75a9136ecd3`. Only `prompts/benchmarks.md` differed.
- **Candidate B** used `d01194b22c32b891f4c8b70448e61fb4a325f24e` for the application, `a8dcc41caf2c7d5bb5fa4e1c1bb1320553ec7f43` for report support and `bb699aeabba8027474b013464398c5e2a9400610` for the isolated target. Neither the block logger nor the extra NDEBUG guards from earlier experiments were applied.
- **Host** was an AMD Ryzen 3 7335U with four cores, eight logical CPUs, 7.2 GiB RAM and WSL2 Linux 6.18.58.1. Application threads were unpinned. Both builds used GCC 15.2, C++20, CMake 4.2.3, Ninja 1.13.2, four build jobs and Release flags `-O3 -DNDEBUG`.
- **Load** was one exchange and one RANDOM client, ID and seed 5, eight tickers, 500 new orders and 500 cancellation attempts with a 20 ms pause after each submission. Loopback TCP and multicast, 262,144 entries per message queue and 1,048,576 entries per logger were unchanged. RANDOM generates requests in `trading_main` and calls the default logging handlers for incoming events.
- **Timing** starts immediately before strategy dispatch and stops on return. The existing unfenced RDTSC readings include formatting and enqueueing the handler's log entry. They exclude prior position and feature work, the subsequent timing log, asynchronous log drain and network transit. Five 200 ms checks against `CLOCK_MONOTONIC_RAW` measured 2.994132–2.994147 GHz. The notebook uses 2.994181 GHz for approximate nanoseconds. All application tables here use raw ticks.
- **Trial design** used the first pair for the HTML comparison, selected before examining results. Both first runs used `scripts/run_local.sh` from the same checkout, with the binaries saved after each build. The four repeats used those exact executables and the launcher's log creation, startup, shutdown and checks. Each run started fresh, with the normal startup delay and no discarded requests. There was a roughly eight-hour gap between the first two runs by the host clock. The second and third pairs ran consecutively. Scheduling, host load and the gap limit inference from this small sample.
- **Analysis** takes the nearest-rank value at `ceil(p × N)` in each sorted run and then the median across three runs per version. The change is `100 × (B − A) / A`. These short, paced runs cannot establish maximum throughput or a general speedup for all trading strategies.

### Reading the HTML

The first table compares all raw RDTSC tags in A1 and B1. The remaining 43 interactive plots show B1 only, with 24 functions and 19 timestamp hops. The renderer drops duplicate observations, removes nonpositive durations and keeps only values strictly inside the 1st and 99th percentiles per plot. The trailing mean spans 1% of retained observations, rounded down with a minimum of one. Use the raw tables to judge tail latency. All 24 table rows matched the logs. Offline Chromium rendered 43 charts with 86 traces.

The TTT plots merge each pair of stages by timestamp and take positive adjacent differences ending at the destination. Consecutive destination events can contribute. Without correlation IDs these values are estimates of hop timing.

## Correctness checks

All six simulations exited successfully and all nine loggers closed in each run. There were 24 RDTSC tags and 18 TTT tags. No reported sequence gaps, packet drops or assertion failures occurred. The validation below compared the following across variants and repeats.

- The order gateway sent 1,000 requests. The matching engine received the same requests in sequence.
- The client received 1,564 responses, comprising 500 acceptances, 564 fill reports, 115 cancellations and 385 cancellation rejects. The strategy received every response with the same payload.
- The publisher and consumer agreed on 1,048 market messages, including 282 trades. The strategy received the expected ordered trade payloads and the ticker, price and side of all 766 book changes. Order and market streams were checked independently because their interleaving can vary.
- All eight final book summaries on each side, per-ticker position summaries and total P&L matched across runs. The logged book summaries cover price levels and quantities. They do not expose every order's position in the queue.

**MAKER and TAKER.** A deterministic queue test ran the actual engines on both revisions. It fed bids, asks, modifications, a buy trade, an acknowledgement, a better bid and a sell trade. MAKER quoted both sides then canceled its acknowledged bid. TAKER bought at the ask, canceled the acknowledged buy and sold at the new bid. Each engine received five book events, two trades and one order acknowledgement. The six outgoing requests matched field by field and their printed forms matched byte for byte. This test covers routing and behavior. The timing tables use RANDOM only.

## Reproduce the experiment

From the repository root on `crtp_benchmark`, stop other simulators using these ports. Run the blocks in one Bash session. Each detached worktree has an independent build directory. This repeats the same workload using the complete launcher on every trial. Output stays in the two worktrees. The build embeds absolute source paths in diagnostic messages, so this uses paths of equal length.

```bash
set -euo pipefail
scratch=$(mktemp -d)
git worktree add --detach "$scratch/A" 08733ad9b46ee5fe39b90453611cd85aab717802
git worktree add --detach "$scratch/B" bb699aeabba8027474b013464398c5e2a9400610
for variant in A B; do
  dir="$scratch/$variant"
  cmake -S "$dir" -B "$dir/cmake-build-release" -G Ninja -DCMAKE_BUILD_TYPE=Release
  cmake --build "$dir/cmake-build-release" -j4
  size "$dir/cmake-build-release/trading_main"
done
git diff --exit-code 08733ad9b46ee5fe39b90453611cd85aab717802 bb699aeabba8027474b013464398c5e2a9400610 -- common exchange

for trial in A1 B1 B2 A2 A3 B3; do
  (cd "$scratch/${trial:0:1}" && bash scripts/run_local.sh) | tee "$scratch/$trial.txt"
  sed -n 's/^Finished. Logs in //p' "$scratch/$trial.txt" > "$scratch/$trial.path"
  test -d "$(cat "$scratch/$trial.path")"
done
mkdir "$scratch/dispatch"
(cd "$scratch/dispatch" && "$scratch/B/cmake-build-release/benchmarks/crtp_benchmark")

a=$(cat "$scratch/A1.path")
b=$(cat "$scratch/B1.path")
uv run --no-project --python 3.12 --with pandas==2.2.3 --with plotly==7.3.0 \
  python "$scratch/B/scripts/notebook_report.py" "$b" --baseline "$a" --client 5
cp "$scratch/B/reports/performance-${b##*/}-client-5.html" \
   "$scratch/crtp-performance-${b##*/}-client-5.html"
```

The report footer records the original Python and package versions. These commands use Python 3.12 for wheel availability. The copy in `$scratch` survives worktree removal. To run just the isolated measurement from this branch, use the following commands.

```bash
cmake -S . -B cmake-build-release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build cmake-build-release --target crtp_benchmark -j4
./cmake-build-release/benchmarks/crtp_benchmark
```

<details>
<summary>Check the six log directories and print the primary raw percentiles</summary>

```bash
mapfile -t paths < <(cat "$scratch"/{A1,B1,B2,A2,A3,B3}.path)
python3 - "${paths[@]}" <<'PY'
from collections import Counter, defaultdict
from pathlib import Path
import re
import sys


def validate(path):
    logs = {p.stem: p.read_text() for p in path.glob('*.log')}
    assert len(logs) == 11 and all(logs.values())
    assert sum(t.count('.log exiting.') for t in logs.values()) == 9
    for t in logs.values():
        assert not re.search(r'Packet drops|Detected gap|FATAL|ASSERT :|Incorrect sequence', t)

    def payload(file, phrase, marker):
        return [s[s.index(marker):].rstrip(']') for s in logs[file].splitlines() if phrase in s]

    def sequence(file, phrase):
        ids = [int(x) for x in re.findall(phrase + r'(\d+)', logs[file])]
        assert ids == list(range(1, len(ids) + 1)) and ids

    engine, server = 'exchange_matching_engine', 'exchange_order_server'
    gateway, consumer = 'trading_order_gateway_5', 'trading_market_data_consumer_5'
    sequence(server, r'Received OMClientRequest \[seq:')
    sequence(gateway, r'Received OMClientResponse \[seq:')
    sequence(consumer, r'Received incremental socket .*?seq:')
    requests = payload(gateway, 'Sending cid:', 'MEClientRequest')
    responses = payload(server, 'Processing cid:', 'MEClientResponse')
    updates = payload('exchange_market_data_publisher', 'Sending seq:', 'MEMarketUpdate')
    assert requests == payload(engine, 'Processing MEClientRequest', 'MEClientRequest')
    assert responses == payload(gateway, 'Received OMClientResponse', 'MEClientResponse')
    assert updates == payload(consumer, 'Received incremental socket', 'MEMarketUpdate')
    assert len(requests) == 1000 and len(responses) == 1564 and len(updates) == 1048
    assert sum('type:TRADE' in s for s in updates) == 282

    trader = 'trading_engine_5'
    assert payload(trader, ' defaultAlgoOnOrderUpdate()', 'MEClientResponse') == responses
    trades = [s for s in updates if 'type:TRADE' in s]
    assert payload(trader, ' defaultAlgoOnTradeUpdate()', 'MEMarketUpdate') == trades
    events = []
    for s in updates:
        if 'type:TRADE' in s:
            events.append(s)
        else:
            fields = dict(re.findall(r'(\w+):(\w+)', s))
            events.append('ticker:{ticker} price:{price} side:{side}'.format(**fields))
    received = [s.split(maxsplit=3)[3].rstrip(']') for s in logs[trader].splitlines()
                if ' defaultAlgoOnOrderBookUpdate()' in s or ' defaultAlgoOnTradeUpdate()' in s]
    assert received == events
    assert Counter(re.findall(r'MEClientResponse \[type:(\w+)', '\n'.join(responses))) == {
        'ACCEPTED': 500, 'FILLED': 564, 'CANCELED': 115, 'CANCEL_REJECTED': 385}

    def books(file):
        rows = [s for s in logs[file].splitlines() if s.startswith(('Ticker:', 'ASKS L:', 'BIDS L:'))]
        assert sum(s.startswith('Ticker:') for s in rows) == 8
        return rows

    positions = [s for s in logs['trading_engine_5'].splitlines() if s.startswith(('TickerId:', 'Total PnL:'))]
    assert len(positions) == 9
    return requests, responses, updates, books(engine), books('trading_engine_5'), positions


def describe(path):
    series = defaultdict(list)
    total = 0
    for p in path.glob('*.log'):
        if '.console.' in p.name:
            continue
        total += p.stat().st_size
        for line in p.read_text().splitlines():
            if ' RDTSC ' in line or ' TTT ' in line:
                stamp, kind, tag, value = line.split()
                assert re.fullmatch(r'\d\d:\d\d:\d\d\.\d{9}', stamp)
                series[kind, tag].append(int(value))
    assert Counter(k for k, t in series) == {'RDTSC': 24, 'TTT': 18}
    times = sorted(series['RDTSC', 'Trading_TradeEngine_algoOnOrderUpdate_'])
    assert len(times) == 1564
    assert len(series['RDTSC', 'Trading_TradeEngine_algoOnOrderBookUpdate_']) == 766
    assert len(series['RDTSC', 'Trading_TradeEngine_algoOnTradeUpdate_']) == 282
    print(path.name, total, [times[k - 1] for k in (782, 1486, 1549)])
    return series


if __name__ == '__main__':
    paths = [Path(arg) for arg in sys.argv[1:]]
    reference = validate(paths[0])
    for path in paths:
        assert validate(path) == reference, path
        describe(path)
PY
```

</details>

<details>
<summary>Verify real MAKER and TAKER orders with the same queue inputs</summary>

```bash
cat > "$scratch/probe.cpp" <<'CPP'
#include "trading/strategy/trade_engine.h"
#include <chrono>
#include <iostream>
#include <thread>

using namespace Common;
using namespace Exchange;

void exercise(AlgoType type, ClientId id) {
  const bool maker = type == AlgoType::MAKER;
  TradeEngineCfgHashMap config{};
  config[0] = {5, 0.1, {10, 100, -100.0}};
  ClientRequestLFQueue out(32);
  ClientResponseLFQueue responses(32);
  MEMarketUpdateLFQueue market(32);
  Trading::TradeEngine engine(id, type, config, &out, &responses, &market);
  engine.start();

  auto publish = [&](MarketUpdateType kind, OrderId oid, Side side, Price price) {
    *market.getNextToWriteTo() = {kind, oid, 0, side, price, 10, 1};
    market.updateWriteIndex();
    while (market.size()) std::this_thread::yield();
  };
  auto expect = [&](ClientRequestType kind, OrderId oid, Side side, Price price) {
    const auto *request = out.getNextToRead();
    ASSERT(request && request->type_ == kind && request->order_id_ == oid &&
           request->client_id_ == id && request->ticker_id_ == 0 && request->side_ == side &&
           request->price_ == price && request->qty_ == 5, "Unexpected request");
    std::cout << request->toString() << '\n';
    out.updateReadIndex();
  };
  publish(MarketUpdateType::ADD, 1, Side::BUY, 100);
  publish(MarketUpdateType::ADD, 2, Side::SELL, 102);
  publish(MarketUpdateType::MODIFY, 1, Side::BUY, 100);
  publish(MarketUpdateType::MODIFY, 2, Side::SELL, 102);
  ASSERT(out.size() == (maker ? 2 : 0), "Unexpected quotes");
  publish(MarketUpdateType::TRADE, OrderId_INVALID, Side::BUY, 102);
  const Price bid = maker ? 100 : 102;
  expect(ClientRequestType::NEW, 1, Side::BUY, bid);
  if (maker) expect(ClientRequestType::NEW, 2, Side::SELL, 102);
  ASSERT(!out.size(), "Extra requests after buy");

  *responses.getNextToWriteTo() = {ClientResponseType::ACCEPTED, id, 0, 1, 10, Side::BUY, bid, 0, 5};
  responses.updateWriteIndex();
  while (responses.size()) std::this_thread::yield();
  publish(MarketUpdateType::ADD, 3, Side::BUY, 101);
  publish(MarketUpdateType::TRADE, OrderId_INVALID, Side::SELL, 101);
  expect(ClientRequestType::CANCEL, 1, Side::BUY, bid);
  if (!maker) expect(ClientRequestType::NEW, 2, Side::SELL, 101);
  ASSERT(!out.size(), "Extra requests after sell");
  engine.stop();
}

int main() {
  exercise(AlgoType::MAKER, 1);
  exercise(AlgoType::TAKER, 3);
}
CPP
for variant in A B; do
  src="$scratch/$variant"
  build="$src/cmake-build-release"
  mkdir "$scratch/check$variant"
  g++ -std=c++20 -O3 -DNDEBUG -I"$src" -I"$src/trading" -I"$src/exchange" \
    "$scratch/probe.cpp" "$build"/CMakeFiles/trading_main.dir/trading/strategy/*.o \
    "$build/common/liblibcommon.a" -pthread -o "$scratch/check$variant/probe"
  (cd "$scratch/check$variant" && timeout 35s ./probe > output)
done
cmp "$scratch"/{checkA,checkB}/output
cat "$scratch/checkB/output"
```

</details>

<details>
<summary>Check the approximate TSC frequency in GHz</summary>

```bash
cat > "$scratch/calibrate.cpp" <<'CPP'
#include <cstdio>
#include <ctime>
#include <unistd.h>
#include <x86intrin.h>
long now() {
  timespec ts;
  clock_gettime(CLOCK_MONOTONIC_RAW, &ts);
  return ts.tv_sec * 1000000000L + ts.tv_nsec;
}
int main() {
  for (int i = 0; i < 5; ++i) {
    auto t = now();
    auto a = __rdtsc();
    usleep(200000);
    auto b = __rdtsc();
    std::printf("%.6f\n", double(b-a)/(now()-t));
  }
}
CPP
g++ -O2 "$scratch/calibrate.cpp" -o "$scratch/calibrate"
"$scratch/calibrate"
```

</details>

After checking the output, use `git worktree remove "$scratch/A"` and `git worktree remove "$scratch/B"`. Save the copied HTML if needed before cleaning up the temporary directory.

## Full implementation patch

The patch includes every changed implementation file. It excludes the subsequent evidence commit containing this document and the generated HTML. A leading `-` removes a line and `+` adds one. Each block preserves Git’s file headers, context, hunk ranges and original whitespace. The command below suppresses spaces on empty context lines. Two lines from the original source retain trailing whitespace in the patch, one in a removed comment and one in unchanged context.

```bash
git -c diff.suppressBlankEmpty=true diff --no-color --no-ext-diff --find-renames -U3 \
  08733ad9b46ee5fe39b90453611cd85aab717802 bb699aeabba8027474b013464398c5e2a9400610
```

### `benchmarks/CMakeLists.txt`

Build the isolated dispatch test alongside the existing executables.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/benchmarks/CMakeLists.txt b/benchmarks/CMakeLists.txt
index 99c00c4..366e579 100644
--- a/benchmarks/CMakeLists.txt
+++ b/benchmarks/CMakeLists.txt
@@ -6,3 +6,5 @@ target_link_libraries(release_benchmark PRIVATE libcommon Threads::Threads)

 add_executable(hash_benchmark hash_benchmark.cpp)
 target_link_libraries(hash_benchmark PRIVATE libexchange libcommon Threads::Threads)
+
+add_executable(crtp_benchmark crtp_benchmark.cpp)
```

</details>

### `benchmarks/crtp_benchmark.cpp`

Time both dispatch paths on identical responses and check their final state.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/benchmarks/crtp_benchmark.cpp b/benchmarks/crtp_benchmark.cpp
new file mode 100644
index 0000000..250b856
--- /dev/null
+++ b/benchmarks/crtp_benchmark.cpp
@@ -0,0 +1,72 @@
+#include <array>
+#include <chrono>
+#include <cstdint>
+#include <functional>
+#include <iomanip>
+#include <iostream>
+#include <type_traits>
+
+#include "exchange/order_server/client_response.h"
+#include "trading/strategy/strategy.h"
+
+namespace {
+using Response = Exchange::MEClientResponse;
+using Batch = std::array<Response, 512>;
+constexpr int repeats = 8192;
+
+// A cheap, order-dependent handler keeps each result observable without formatting or I/O.
+struct Probe final : Trading::Strategy<Probe> {
+  std::uint64_t checksum = 0;
+
+  void onOrderUpdate(const Response *response) noexcept {
+    checksum = (checksum << 1) + checksum + response->client_order_id_;
+  }
+};
+
+static_assert(!std::is_default_constructible_v<Trading::Strategy<Probe>>);
+static_assert(!std::is_copy_constructible_v<Trading::Strategy<Probe>>);
+
+// Keep the timed loop separate from construction of the type-erased wrapper.
+template<typename Callback>
+[[gnu::noinline]] double measure(const Batch &batch, Probe &probe, const Callback &callback) {
+  probe.checksum = 0;
+  const auto start = std::chrono::steady_clock::now();
+  for (int i = 0; i < repeats; ++i) {
+    for (const auto &response : batch)
+      callback(&response);
+  }
+  // Require the final state before reading the clock, even for a fully inlined callback.
+  asm volatile("" : : "r"(probe.checksum) : "memory");
+  const auto elapsed = std::chrono::steady_clock::now() - start;
+  return std::chrono::duration<double, std::nano>(elapsed).count() / (batch.size() * repeats);
+}
+}  // namespace
+
+int main() {
+  Batch batch{};
+  for (std::size_t i = 0; i < batch.size(); ++i)
+    batch[i].client_order_id_ = 5000 + i;
+
+  Probe control, candidate;
+  std::function<void(const Response *)> erased = [&control](const Response *r) { control.onOrderUpdate(r); };
+  Trading::Strategy<Probe> &strategy = candidate;
+  auto direct = [&strategy](const Response *r) { strategy.dispatchOrder(r); };
+  std::cout << "pair,first,calls,function_ns,crtp_ns,checksum\n" << std::fixed << std::setprecision(6);
+  for (int pair = 0; pair <= 10; ++pair) {
+    double a, b;
+    if (pair % 2) {
+      a = measure(batch, control, erased);
+      b = measure(batch, candidate, direct);
+    } else {
+      b = measure(batch, candidate, direct);
+      a = measure(batch, control, erased);
+    }
+    if (!control.checksum || control.checksum != candidate.checksum) {
+      std::cerr << "Callback checksum mismatch or empty output\n";
+      return 1;
+    }
+    if (pair)
+      std::cout << pair << ',' << (pair % 2 ? 'A' : 'B') << ',' << batch.size() * repeats
+                << ',' << a << ',' << b << ',' << control.checksum << '\n';
+  }
+}
```

</details>

### `scripts/notebook_report.py`

Reuse the optional paired percentile table from the previous benchmark, retaining the notebook plots.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/scripts/notebook_report.py b/scripts/notebook_report.py
index 9d0da40..099ffcf 100644
--- a/scripts/notebook_report.py
+++ b/scripts/notebook_report.py
@@ -14,6 +14,7 @@ from plotly.offline import get_plotlyjs
 root = Path(__file__).resolve().parents[1]
 parser = argparse.ArgumentParser(description=__doc__)
 parser.add_argument('run', type=Path, nargs='?')
+parser.add_argument('--baseline', type=Path, help='compare raw RDTSC percentiles with another run on this host')
 parser.add_argument('--client', type=int, default=5)
 args = parser.parse_args()
 run = args.run
@@ -39,17 +40,60 @@ for cell in book['cells']:
             if key in ('TSC_GHZ', 'HOPS'):
                 settings[key] = ast.literal_eval(node.value)

-records = {'RDTSC': [], 'TTT': []}
-for pattern in ('exchange*.log', f'*_{args.client}.log'):
-    paths = sorted(run.glob(pattern))
-    if not paths:
-        parser.error(f'No {pattern} in {run}')
-    for path in paths:
-        with path.open(errors='replace') as log:
-            for line in log:
-                parts = line.split()
-                if len(parts) == 4 and parts[1] in records and parts[3].isdigit():
-                    records[parts[1]].append((parts[0], parts[2], int(parts[3])))
+def load_records(directory):
+    records = {'RDTSC': [], 'TTT': []}
+    for pattern in ('exchange*.log', f'*_{args.client}.log'):
+        paths = sorted(directory.glob(pattern))
+        if not paths:
+            parser.error(f'No {pattern} in {directory}')
+        for path in paths:
+            with path.open(errors='replace') as log:
+                for line in log:
+                    parts = line.split()
+                    if len(parts) == 4 and parts[1] in records and parts[3].isdigit():
+                        records[parts[1]].append((parts[0], parts[2], int(parts[3])))
+    return records
+
+
+def compare_runs(control, candidate):
+    def stats(rows):
+        samples = {}
+        for _, tag, ticks in rows:
+            samples.setdefault(tag, []).append(ticks)
+        result = {}
+        for tag, values in samples.items():
+            values.sort()
+            n = len(values)
+            result[tag] = [n] + [values[(q * n - 1) // 100] for q in (50, 95, 99)]
+        return result
+
+    before, after = stats(control['RDTSC']), stats(candidate['RDTSC'])
+    if not before:
+        parser.error('No RDTSC observations in baseline')
+    rows = []
+    for tag in sorted(before.keys() | after.keys()):
+        cells = []
+        for i in range(4):
+            values = [data[tag][i] if tag in data else None for data in (before, after)]
+            cells.extend(f'<td>{v:,}</td>' if v is not None else '<td>—</td>' for v in values)
+            if i:
+                a, b = values
+                change = f'{100 * (b - a) / a:+.1f}%' if a and b is not None else '—'
+                cells.append(f'<td><b>{change}</b></td>')
+        rows.append(f'<tr><th>{escape(tag)}</th>{"".join(cells)}</tr>')
+    return f'''<section><h2>Run comparison · TSC ticks</h2>
+    <p>A = {escape(args.baseline.name)} (baseline) · B = {escape(run.name)} (charted below).
+    All recorded RDTSC samples, nearest-rank percentiles. Negative changes indicate fewer ticks.
+    Counts may vary with packet batching. A dash means missing data or an undefined change.</p>
+    <div style="overflow:auto"><table><thead>
+    <tr><th>Function</th><th colspan="2">Samples</th><th colspan="3">P50</th>
+    <th colspan="3">P95</th><th colspan="3">P99</th></tr>
+    <tr><th></th><th>A</th><th>B</th>{'<th>A</th><th>B</th><th>Δ</th>' * 3}</tr>
+    </thead><tbody>{''.join(rows)}</tbody></table></div></section>'''
+
+
+records = load_records(run)
+comparison = compare_runs(load_records(args.baseline), records) if args.baseline else ''


 def frame(kind):
@@ -119,6 +163,9 @@ output.write_text(f"""<!doctype html><html lang="en"><meta charset="utf-8">
 <style>
 body{{font:16px/1.55 system-ui;color:#183045;max-width:1040px;margin:40px auto;padding:0 20px}}
 header{{background:#112e46;color:white;padding:24px;border-radius:10px}}
+section table{{font:12px/1.5 monospace;border-collapse:collapse;width:100%;white-space:nowrap}}
+section th,section td{{padding:5px;border-bottom:1px solid #dae2ea;text-align:right}}
+section th:first-child{{text-align:left}}section thead{{background:#e5eff4}}section tr:hover{{background:#eef7f7}}
 summary,a{{cursor:pointer;color:#006b77}}a{{display:block}}details,h2{{margin:32px 0}}
 article{{overflow:auto;border-top:1px solid #ccdbe4;padding:16px 0;break-inside:avoid}}
 h3{{font-size:17px}}footer{{position:fixed;bottom:10px;right:12px;background:white;padding:6px}}
@@ -127,6 +174,7 @@ h3{{font-size:17px}}footer{{position:fixed;bottom:10px;right:12px;background:whi
 <header id="top">TRADING SYSTEM · {escape(run.name)} · EXCHANGE + CLIENT {args.client}
 <h1>Trading system performance</h1>
 {len(rdtsc):,} function measurements · {len(ttt):,} stage timestamps · {settings['TSC_GHZ']} GHz TSC</header>
+{comparison}
 <p>Times use the simulation clock. Each series excludes nonpositive values and observations
 at or outside its 1st and 99th percentiles. The rolling mean uses a trailing window of 1% of
 retained samples, rounded down with a minimum of one.</p>
```

</details>

### `trading/strategy/liquidity_taker.cpp`

Remove the captured lambdas installed by the taker constructor.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/trading/strategy/liquidity_taker.cpp b/trading/strategy/liquidity_taker.cpp
index 986dde8..c1a5f51 100644
--- a/trading/strategy/liquidity_taker.cpp
+++ b/trading/strategy/liquidity_taker.cpp
@@ -1,17 +1,8 @@
 #include "liquidity_taker.h"

-#include "trade_engine.h"
-
 namespace Trading {
-
-  LiquidityTaker::LiquidityTaker(Common::Logger *logger, TradeEngine *trade_engine, const FeatureEngine *feature_engine,
-                           OrderManager *order_manager, const TradeEngineCfgHashMap &ticker_cfg)
+  LiquidityTaker::LiquidityTaker(Common::Logger *logger, const FeatureEngine *feature_engine,
+                                 OrderManager *order_manager, const TradeEngineCfgHashMap &ticker_cfg)
       : feature_engine_(feature_engine), order_manager_(order_manager), logger_(logger),
-        ticker_cfg_(ticker_cfg) {
-    trade_engine->algoOnOrderBookUpdate_ = [this](auto ticker_id, auto price, auto side, auto book) {
-      onOrderBookUpdate(ticker_id, price, side, book);
-    };
-    trade_engine->algoOnTradeUpdate_ = [this](auto market_update, auto book) { onTradeUpdate(market_update, book); };
-    trade_engine->algoOnOrderUpdate_ = [this](auto client_response) { onOrderUpdate(client_response); };
-  }
+        ticker_cfg_(ticker_cfg) {}
 }
```

</details>

### `trading/strategy/liquidity_taker.h`

Expose the taker handlers through the typed strategy base.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/trading/strategy/liquidity_taker.h b/trading/strategy/liquidity_taker.h
index 9727a2f..994f1d9 100644
--- a/trading/strategy/liquidity_taker.h
+++ b/trading/strategy/liquidity_taker.h
@@ -5,13 +5,14 @@

 #include "order_manager.h"
 #include "feature_engine.h"
+#include "strategy.h"

 using namespace Common;

 namespace Trading {
-  class LiquidityTaker {
+  class LiquidityTaker final : public Strategy<LiquidityTaker> {
   public:
-    LiquidityTaker(Common::Logger *logger, TradeEngine *trade_engine, const FeatureEngine *feature_engine,
+    LiquidityTaker(Common::Logger *logger, const FeatureEngine *feature_engine,
                    OrderManager *order_manager,
                    const TradeEngineCfgHashMap &ticker_cfg);

```

</details>

### `trading/strategy/market_maker.cpp`

Remove the engine dependency and the three runtime bindings from the maker constructor.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/trading/strategy/market_maker.cpp b/trading/strategy/market_maker.cpp
index b08294c..8410745 100644
--- a/trading/strategy/market_maker.cpp
+++ b/trading/strategy/market_maker.cpp
@@ -1,24 +1,8 @@
 #include "market_maker.h"

-#include "trade_engine.h"
-
 namespace Trading {
-
-  /*
-    A pointer to a TradeEngine object, which will be used to bind the algoOnOrderBookUpdate, algoOnTradeUpdate, and algoOnOrderUpdate callbacks in the parent TradeEngine instance to the corresponding methods in the MarketMaker object. 
-    This is so that the MarketMaker trading strategy receives and processes the callbacks when TradeEngine receives them.
-    A pointer to a constant FeatureEngine object, which will be stored in the feature_engine_ data member and used to extract the feature values this algorithm needs, as described before.
-    A pointer to an OrderManager object, which will be used to manage the orders for this strategy, and the constructor will simply be saved in the order_manager_ data member.
-    A reference to a constant TradeEngineCfgHashMap, which will be saved in the ticker_cfg_ member and used to make trading decisions
-  */
-  MarketMaker::MarketMaker(Common::Logger *logger, TradeEngine *trade_engine, const FeatureEngine *feature_engine,
+  MarketMaker::MarketMaker(Common::Logger *logger, const FeatureEngine *feature_engine,
                            OrderManager *order_manager, const TradeEngineCfgHashMap &ticker_cfg)
       : feature_engine_(feature_engine), order_manager_(order_manager), logger_(logger),
-        ticker_cfg_(ticker_cfg) {
-    trade_engine->algoOnOrderBookUpdate_ = [this](auto ticker_id, auto price, auto side, auto book) {
-      onOrderBookUpdate(ticker_id, price, side, book);
-    };
-    trade_engine->algoOnTradeUpdate_ = [this](auto market_update, auto book) { onTradeUpdate(market_update, book); };
-    trade_engine->algoOnOrderUpdate_ = [this](auto client_response) { onOrderUpdate(client_response); };
-  }
+        ticker_cfg_(ticker_cfg) {}
 }
```

</details>

### `trading/strategy/market_maker.h`

Make the maker a concrete CRTP strategy.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/trading/strategy/market_maker.h b/trading/strategy/market_maker.h
index e416282..ed9be72 100644
--- a/trading/strategy/market_maker.h
+++ b/trading/strategy/market_maker.h
@@ -5,13 +5,14 @@

 #include "order_manager.h"
 #include "feature_engine.h"
+#include "strategy.h"

 using namespace Common;

 namespace Trading {
-  class MarketMaker {
+  class MarketMaker final : public Strategy<MarketMaker> {
   public:
-    MarketMaker(Common::Logger *logger, TradeEngine *trade_engine, const FeatureEngine *feature_engine,
+    MarketMaker(Common::Logger *logger, const FeatureEngine *feature_engine,
                 OrderManager *order_manager,
                 const TradeEngineCfgHashMap &ticker_cfg);

```

</details>

### `trading/strategy/market_order_book.cpp`

Report the event after applying the same book updates, with an early return for trades.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/trading/strategy/market_order_book.cpp b/trading/strategy/market_order_book.cpp
index a8271c4..bae07ee 100644
--- a/trading/strategy/market_order_book.cpp
+++ b/trading/strategy/market_order_book.cpp
@@ -1,6 +1,6 @@
 #include "market_order_book.h"

-#include "trade_engine.h"
+#include "common/perf_utils.h"

 namespace Trading {
   MarketOrderBook::MarketOrderBook(TickerId ticker_id, Logger *logger)
@@ -12,13 +12,12 @@ namespace Trading {
                  Common::getCurrentTimeStr(&time_str_), toString(false, true));

     // resets the internal data members
-    trade_engine_ = nullptr;
     bids_by_price_ = asks_by_price_ = nullptr;
     oid_to_order_.fill(nullptr);
   }

   
-  auto MarketOrderBook::onMarketUpdate(const Exchange::MEMarketUpdate *market_update) noexcept -> void {
+  auto MarketOrderBook::onMarketUpdate(const Exchange::MEMarketUpdate *market_update) noexcept -> Event {
     // both represent if BBO will need to be updated because of this market update
     const auto bid_updated = (bids_by_price_ && market_update->side_ == Side::BUY && market_update->price_ >= bids_by_price_->price_);
     const auto ask_updated = (asks_by_price_ && market_update->side_ == Side::SELL && market_update->price_ <= asks_by_price_->price_);
@@ -44,12 +43,8 @@ namespace Trading {
         END_MEASURE(Trading_MarketOrderBook_removeOrder, (*logger_));
       }
         break;
-      case Exchange::MarketUpdateType::TRADE: {
-        // trade messages do not update the order book in our market data protocol, so the subsequent code after this switch case does not need to be executed
-        trade_engine_->onTradeUpdate(market_update, this);
-        return;
-      }
-        break;
+      case Exchange::MarketUpdateType::TRADE:
+        return Event::Trade;
       // the book needs to be cleared because we dropped a packet and are recovering from the snapshot stream
       case Exchange::MarketUpdateType::CLEAR: {
         for (auto &order: oid_to_order_) {
@@ -89,8 +84,7 @@ namespace Trading {
     logger_->log("%:% %() % % %", __FILE__, __LINE__, __FUNCTION__,
                  Common::getCurrentTimeStr(&time_str_), market_update->toString(), bbo_.toString());

-    // it notifies the TradeEngine engine that the order book was updated
-    trade_engine_->onOrderBookUpdate(market_update->ticker_id_, market_update->price_, market_update->side_, this);
+    return Event::BookUpdate;
   }

   auto MarketOrderBook::toString(bool detailed, bool validity_check) const -> std::string {
```

</details>

### `trading/strategy/market_order_book.h`

Replace the back-pointer to the engine with a typed event result.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/trading/strategy/market_order_book.h b/trading/strategy/market_order_book.h
index 6b608b1..d494717 100644
--- a/trading/strategy/market_order_book.h
+++ b/trading/strategy/market_order_book.h
@@ -8,20 +8,15 @@
 #include "exchange/market_data/market_update.h"

 namespace Trading {
-  class TradeEngine;
-
   class MarketOrderBook final {
   public:
     MarketOrderBook(TickerId ticker_id, Logger *logger);

     ~MarketOrderBook();

-    auto onMarketUpdate(const Exchange::MEMarketUpdate *market_update) noexcept -> void;
-
-    // Additional utility method called setTradeEngine(), which is a better method to set the trade_engine_ variable with an instance of a TradeEngine object
-    auto setTradeEngine(TradeEngine *trade_engine) {
-      trade_engine_ = trade_engine;
-    }
+    // The caller dispatches trades immediately and book changes after the BBO refresh.
+    enum class Event { Trade, BookUpdate };
+    [[nodiscard]] auto onMarketUpdate(const Exchange::MEMarketUpdate *market_update) noexcept -> Event;

     auto updateBBO(bool update_bid, bool update_ask) noexcept {
       // check whether we need to update the bid side
@@ -76,8 +71,6 @@ namespace Trading {
   private:
     const TickerId ticker_id_;

-    TradeEngine *trade_engine_ = nullptr;
-
     // used to track MarketOrder objects by OrderId
     OrderHashMap oid_to_order_;

```

</details>

### `trading/strategy/strategy.h`

Define the CRTP interface and prevent construction of a standalone base.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/trading/strategy/strategy.h b/trading/strategy/strategy.h
new file mode 100644
index 0000000..2d1a747
--- /dev/null
+++ b/trading/strategy/strategy.h
@@ -0,0 +1,37 @@
+#pragma once
+
+#include "common/types.h"
+
+namespace Exchange {
+  struct MEClientResponse;
+  struct MEMarketUpdate;
+}
+
+namespace Trading {
+  class MarketOrderBook;
+
+  // Only the matching derived class can construct this CRTP base.
+  template<typename Derived>
+  class Strategy {
+    friend Derived;
+    Strategy() = default;
+    Strategy(const Strategy &) = delete;
+    Strategy &operator=(const Strategy &) = delete;
+
+  protected:
+    ~Strategy() = default;
+
+  public:
+    void dispatchBook(Common::TickerId ticker, Common::Price price, Common::Side side, MarketOrderBook *book) noexcept {
+      static_cast<Derived &>(*this).onOrderBookUpdate(ticker, price, side, book);
+    }
+
+    void dispatchTrade(const Exchange::MEMarketUpdate *trade, MarketOrderBook *book) noexcept {
+      static_cast<Derived &>(*this).onTradeUpdate(trade, book);
+    }
+
+    void dispatchOrder(const Exchange::MEClientResponse *response) noexcept {
+      static_cast<Derived &>(*this).onOrderUpdate(response);
+    }
+  };
+}
```

</details>

### `trading/strategy/trade_engine.cpp`

Select one specialized event loop and keep the three timers around the new dispatch calls.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/trading/strategy/trade_engine.cpp b/trading/strategy/trade_engine.cpp
index 33a4fec..21b4a76 100644
--- a/trading/strategy/trade_engine.cpp
+++ b/trading/strategy/trade_engine.cpp
@@ -15,22 +15,12 @@ namespace Trading {
         risk_manager_(&logger_, &position_keeper_, ticker_cfg) {
     for (size_t i = 0; i < ticker_order_book_.size(); ++i) {
       ticker_order_book_[i] = new MarketOrderBook(i, &logger_);
-      ticker_order_book_[i]->setTradeEngine(this);
     }

-    // Initialize the function wrappers for the callbacks for order book changes, trade events and client responses.
-    algoOnOrderBookUpdate_ = [this](auto ticker_id, auto price, auto side, auto book) {
-      defaultAlgoOnOrderBookUpdate(ticker_id, price, side, book);
-    };
-    algoOnTradeUpdate_ = [this](auto market_update, auto book) { defaultAlgoOnTradeUpdate(market_update, book); };
-    algoOnOrderUpdate_ = [this](auto client_response) { defaultAlgoOnOrderUpdate(client_response); };
-
-    // Create the trading algorithm instance based on the AlgoType provided.
-    // The constructor will override the callbacks above for order book changes, trade events and client responses.
     if (algo_type == AlgoType::MAKER) {
-      mm_algo_ = new MarketMaker(&logger_, this, &feature_engine_, &order_manager_, ticker_cfg);
+      mm_algo_ = new MarketMaker(&logger_, &feature_engine_, &order_manager_, ticker_cfg);
     } else if (algo_type == AlgoType::TAKER) {
-      taker_algo_ = new LiquidityTaker(&logger_, this, &feature_engine_, &order_manager_, ticker_cfg);
+      taker_algo_ = new LiquidityTaker(&logger_, &feature_engine_, &order_manager_, ticker_cfg);
     }

     for (TickerId i = 0; i < ticker_cfg.size(); ++i) {
@@ -73,12 +63,21 @@ namespace Trading {
   /// Main loop for this thread - processes incoming client responses and market data updates which in turn may generate client requests.
   auto TradeEngine::run() noexcept -> void {
     logger_.log("%:% %() %\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str_));
+    // Select once per engine thread. Each loop has a concrete strategy type.
+    if (mm_algo_) return runWith(*mm_algo_);
+    if (taker_algo_) return runWith(*taker_algo_);
+    DefaultStrategy fallback(*this);
+    runWith(fallback);
+  }
+
+  template<typename Algo>
+  void TradeEngine::runWith(Strategy<Algo> &algo) noexcept {
     while (run_) {
       for (auto client_response = incoming_ogw_responses_->getNextToRead(); client_response; client_response = incoming_ogw_responses_->getNextToRead()) {
         TTT_MEASURE(T9t_TradeEngine_LFQueue_read, logger_);
         logger_.log("%:% %() % Processing %\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str_),
                     client_response->toString().c_str());
-        onOrderUpdate(client_response);
+        onOrderUpdate(algo, client_response);
         incoming_ogw_responses_->updateReadIndex();
         last_event_time_ = Common::getCurrentNanos();
       }
@@ -89,7 +88,12 @@ namespace Trading {
                     market_update->toString().c_str());
         ASSERT(market_update->ticker_id_ < ticker_order_book_.size(),
                "Unknown ticker-id on update:" + market_update->toString());
-        ticker_order_book_[market_update->ticker_id_]->onMarketUpdate(market_update);
+        auto *book = ticker_order_book_[market_update->ticker_id_];
+        if (book->onMarketUpdate(market_update) == MarketOrderBook::Event::Trade) {
+          onTradeUpdate(algo, market_update, book);
+        } else {
+          onOrderBookUpdate(algo, market_update->ticker_id_, market_update->price_, market_update->side_, book);
+        }
         incoming_md_updates_->updateReadIndex();
         last_event_time_ = Common::getCurrentNanos();
       }
@@ -97,7 +101,8 @@ namespace Trading {
   }

   /// Process changes to the order book - updates the position keeper, feature engine and informs the trading algorithm about the update.
-  auto TradeEngine::onOrderBookUpdate(TickerId ticker_id, Price price, Side side, MarketOrderBook *book) noexcept -> void {
+  template<typename Algo>
+  auto TradeEngine::onOrderBookUpdate(Strategy<Algo> &algo, TickerId ticker_id, Price price, Side side, MarketOrderBook *book) noexcept -> void {
     logger_.log("%:% %() % ticker:% price:% side:%\n", __FILE__, __LINE__, __FUNCTION__,
                 Common::getCurrentTimeStr(&time_str_), ticker_id, Common::priceToString(price).c_str(),
                 Common::sideToString(side).c_str());
@@ -113,12 +118,13 @@ namespace Trading {
     END_MEASURE(Trading_FeatureEngine_onOrderBookUpdate, logger_);
     // so that the trading strategy can receive the notification about the order book update
     START_MEASURE(Trading_TradeEngine_algoOnOrderBookUpdate_);
-    algoOnOrderBookUpdate_(ticker_id, price, side, book);
+    algo.dispatchBook(ticker_id, price, side, book);
     END_MEASURE(Trading_TradeEngine_algoOnOrderBookUpdate_, logger_);
   }

   /// Process trade events - updates the  feature engine and informs the trading algorithm about the trade event.
-  auto TradeEngine::onTradeUpdate(const Exchange::MEMarketUpdate *market_update, MarketOrderBook *book) noexcept -> void {
+  template<typename Algo>
+  auto TradeEngine::onTradeUpdate(Strategy<Algo> &algo, const Exchange::MEMarketUpdate *market_update, MarketOrderBook *book) noexcept -> void {
     logger_.log("%:% %() % %\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str_),
                 market_update->toString().c_str());

@@ -127,12 +133,13 @@ namespace Trading {
     feature_engine_.onTradeUpdate(market_update, book);
     END_MEASURE(Trading_FeatureEngine_onTradeUpdate, logger_);
     START_MEASURE(Trading_TradeEngine_algoOnTradeUpdate_);
-    algoOnTradeUpdate_(market_update, book);
+    algo.dispatchTrade(market_update, book);
     END_MEASURE(Trading_TradeEngine_algoOnTradeUpdate_, logger_);
   }

   /// Process client responses - updates the position keeper and informs the trading algorithm about the response.
-  auto TradeEngine::onOrderUpdate(const Exchange::MEClientResponse *client_response) noexcept -> void {
+  template<typename Algo>
+  auto TradeEngine::onOrderUpdate(Strategy<Algo> &algo, const Exchange::MEClientResponse *client_response) noexcept -> void {
     logger_.log("%:% %() % %\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str_),
                 client_response->toString().c_str());

@@ -142,7 +149,7 @@ namespace Trading {
       END_MEASURE(Trading_PositionKeeper_addFill, logger_);
     }
     START_MEASURE(Trading_TradeEngine_algoOnOrderUpdate_);
-    algoOnOrderUpdate_(client_response);
+    algo.dispatchOrder(client_response);
     END_MEASURE(Trading_TradeEngine_algoOnOrderUpdate_, logger_);
   }
 }
```

</details>

### `trading/strategy/trade_engine.h`

Remove type-erased callback storage and adapt the default logging strategy.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/trading/strategy/trade_engine.h b/trading/strategy/trade_engine.h
index 81745e6..eee2df7 100644
--- a/trading/strategy/trade_engine.h
+++ b/trading/strategy/trade_engine.h
@@ -1,7 +1,5 @@
 #pragma once

-#include <functional>
-
 #include "common/thread_utils.h"
 #include "common/time_utils.h"
 #include "common/lf_queue.h"
@@ -19,6 +17,7 @@
 #include "order_manager.h"
 #include "risk_manager.h"

+#include "strategy.h"
 #include "market_maker.h"
 #include "liquidity_taker.h"

@@ -61,20 +60,6 @@ namespace Trading {
     /// Write a client request to the lock free queue for the order server to consume and send to the exchange.
     auto sendClientRequest(const Exchange::MEClientRequest *client_request) noexcept -> void;

-    /// Process changes to the order book - updates the position keeper, feature engine and informs the trading algorithm about the update.
-    auto onOrderBookUpdate(TickerId ticker_id, Price price, Side side, MarketOrderBook *book) noexcept -> void;
-
-    /// Process trade events - updates the  feature engine and informs the trading algorithm about the trade event.
-    auto onTradeUpdate(const Exchange::MEMarketUpdate *market_update, MarketOrderBook *book) noexcept -> void;
-
-    /// Process client responses - updates the position keeper and informs the trading algorithm about the response.
-    auto onOrderUpdate(const Exchange::MEClientResponse *client_response) noexcept -> void;
-
-    /// Function wrappers to dispatch order book updates, trade events and client responses to the trading algorithm.
-    std::function<void(TickerId ticker_id, Price price, Side side, MarketOrderBook *book)> algoOnOrderBookUpdate_;
-    std::function<void(const Exchange::MEMarketUpdate *market_update, MarketOrderBook *book)> algoOnTradeUpdate_;
-    std::function<void(const Exchange::MEClientResponse *client_response)> algoOnOrderUpdate_;
-
     // simply initializes the last_event_time_ variable with the current time
     auto initLastEventTime() {
       last_event_time_ = Common::getCurrentNanos();
@@ -137,7 +122,37 @@ namespace Trading {
     MarketMaker *mm_algo_ = nullptr;
     LiquidityTaker *taker_algo_ = nullptr;

-    /// Default methods to initialize the function wrappers.
+    template<typename Algo>
+    void runWith(Strategy<Algo> &algo) noexcept;
+
+    /// Process changes to the order book - updates the position keeper, feature engine and informs the trading algorithm about the update.
+    template<typename Algo>
+    auto onOrderBookUpdate(Strategy<Algo> &algo, TickerId ticker_id, Price price, Side side, MarketOrderBook *book) noexcept -> void;
+
+    /// Process trade events - updates the  feature engine and informs the trading algorithm about the trade event.
+    template<typename Algo>
+    auto onTradeUpdate(Strategy<Algo> &algo, const Exchange::MEMarketUpdate *market_update, MarketOrderBook *book) noexcept -> void;
+
+    /// Process client responses - updates the position keeper and informs the trading algorithm about the response.
+    template<typename Algo>
+    auto onOrderUpdate(Strategy<Algo> &algo, const Exchange::MEClientResponse *client_response) noexcept -> void;
+
+    // RANDOM sends requests from trading_main and uses the original logging handlers.
+    struct DefaultStrategy final : Strategy<DefaultStrategy> {
+      explicit DefaultStrategy(TradeEngine &engine) : engine_(engine) {}
+      TradeEngine &engine_;
+
+      void onOrderBookUpdate(TickerId ticker, Price price, Side side, MarketOrderBook *book) noexcept {
+        engine_.defaultAlgoOnOrderBookUpdate(ticker, price, side, book);
+      }
+      void onTradeUpdate(const Exchange::MEMarketUpdate *trade, MarketOrderBook *book) noexcept {
+        engine_.defaultAlgoOnTradeUpdate(trade, book);
+      }
+      void onOrderUpdate(const Exchange::MEClientResponse *response) noexcept {
+        engine_.defaultAlgoOnOrderUpdate(response);
+      }
+    };
+
     auto defaultAlgoOnOrderBookUpdate(TickerId ticker_id, Price price, Side side, MarketOrderBook *) noexcept -> void {
       logger_.log("%:% %() % ticker:% price:% side:%\n", __FILE__, __LINE__, __FUNCTION__,
                   Common::getCurrentTimeStr(&time_str_), ticker_id, Common::priceToString(price).c_str(),
```

</details>
