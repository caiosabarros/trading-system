# Release diagnostics with NDEBUG

[Offline comparison and 43 charts](../reports/ndebug-performance-run-6HdI4R7n-client-5.html) · [Full implementation patch](#full-implementation-patch) · [Benchmark protocol](../prompts/benchmarks.md)

**Matching-engine request P50 changed from 254,760 to 177,810 TSC ticks (-30.2%)** across three pairs. That is approximately 85.09 to 59.39 µs. P99 changed by -20.0%. The nine component logs shrank from 9,155,620 to 7,499,084 bytes per run (-18.1%). These figures are medians of per-run statistics.

**Question.** Can the simulator spend less time on each request by compiling out redundant diagnostic work while keeping the business results, safeguards and timing evidence intact? The primary criterion was lower request P50 with identical ordered business outputs and final book summaries. P99 and the loss of diagnostic detail are the main trade-offs.

## Three paired simulations

A is the original Release build from `main`. B is the same build with two redundant pool checks and seven diagnostic log statements compiled out. All changes below compare B against A regardless of trial order. Each row covers 1,000 matching-engine requests. Times are raw ticks. All nine application logs count toward bytes, excluding the two console captures.

| Trial | Run ID | P50 | P95 | P99 | Log bytes |
| --- | --- | ---: | ---: | ---: | ---: |
| A1 | `run-AXK1dTCj` | 254,760 | 2,238,300 | 4,026,660 | 9,155,620 |
| B1 | `run-6HdI4R7n` | 177,810 | 1,824,689 | 3,222,254 | 7,515,633 |
| B2 | `run-ts1gUunc` | 187,740 | 1,752,331 | 4,082,115 | 7,499,084 |
| A2 | `run-CVQUOTYz` | 267,810 | 2,551,141 | 9,501,360 | 9,177,918 |
| A3 | `run-KEQX6ZFq` | 242,580 | 2,338,739 | 3,777,195 | 9,153,165 |
| B3 | `run-hfSWh4nD` | 165,480 | 1,327,006 | 2,533,185 | 7,491,671 |

| Pair and order | Δ P50 | Δ P95 | Δ P99 | Δ log bytes |
| --- | ---: | ---: | ---: | ---: |
| A1 → B1 | -30.2% | -18.5% | -20.0% | -17.9% |
| B2 → A2 | -29.9% | -31.3% | -57.0% | -18.3% |
| A3 → B3 | -31.8% | -43.3% | -32.9% | -18.2% |

**Recommendation.** Keep the guards for this simulator's Release runs when matching-engine latency is the priority. Median request time fell in all three pairs, by 29.9% to 31.8%, and all business outputs matched. Use Debug when tracing a request through individual queues. With only three pairs, the size of the tail improvement is uncertain. Baseline P99 alone varied from 3.78 to 9.50 million ticks.

The gains were uneven. Median FIFO sequencing time fell 70.2%, while median multicast send time rose 30.0% (360 ticks) and the client's market data receive callback rose 20.3%. The paced workload measures request processing and leaves maximum throughput open. Before deploying these guards more broadly, repeat the comparison under sustained load with multiple clients, measure correlated end-to-end latency and test the pool and logging guards separately.

### Where time changed

The table uses every unfiltered function tag. Click to inspect regressions as well as improvements. Sample counts are per run, or the range across runs. The three pairs of columns show the median per-run percentiles in ticks.

<details>
<summary>All 24 functions</summary>

| Function | N | P50 A → B | Δ P50 | P95 A → B | P99 A → B | Δ P99 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `Exchange_FIFOSequencer_addClientRequest` | 1000 | 570 → 720 | +26.3% | 1,110 → 1,530 | 1,500 → 1,890 | +26.0% |
| `Exchange_FIFOSequencer_sequenceAndPublish` | 999–1000 | 51,300 → 15,300 | -70.2% | 73,530 → 20,010 | 170,939 → 55,950 | -67.3% |
| `Exchange_MEOrderBook_add` | 500 | 425,460 → 260,100 | -38.9% | 2,872,561 → 2,132,400 | 4,995,030 → 3,373,830 | -32.5% |
| `Exchange_MEOrderBook_addOrder` | 369 | 2,340 → 1,050 | -55.1% | 3,990 → 2,310 | 27,000 → 3,240 | -88.0% |
| `Exchange_MEOrderBook_cancel` | 500 | 67,530 → 40,230 | -40.4% | 509,640 → 171,060 | 1,004,264 → 461,701 | -54.0% |
| `Exchange_MEOrderBook_checkForMatch` | 500 | 3,000 → 3,270 | +9.0% | 2,505,990 → 1,541,761 | 4,440,001 → 2,968,126 | -33.2% |
| `Exchange_MEOrderBook_match` | 282 | 798,690 → 329,520 | -58.7% | 1,844,699 → 1,173,750 | 3,252,555 → 2,937,826 | -9.7% |
| `Exchange_MEOrderBook_removeOrder` | 272 | 5,070 → 4,860 | -4.1% | 6,750 → 8,130 | 8,640 → 11,100 | +28.5% |
| `Exchange_MatchingEngine_processClientRequest` | 1000 | 254,760 → 177,810 | -30.2% | 2,338,739 → 1,752,331 | 4,026,660 → 3,222,254 | -20.0% |
| `Exchange_McastSocket_send` | 1048 | 1,200 → 1,560 | +30.0% | 2,190 → 2,730 | 2,760 → 3,690 | +33.7% |
| `Exchange_TCPSocket_send` | 1564 | 420 → 540 | +28.6% | 990 → 1,170 | 1,560 → 1,530 | -1.9% |
| `Trading_FeatureEngine_onOrderBookUpdate` | 766 | 17,310 → 17,610 | +1.7% | 45,060 → 76,920 | 305,100 → 231,270 | -24.2% |
| `Trading_FeatureEngine_onTradeUpdate` | 282 | 21,000 → 27,660 | +31.7% | 204,930 → 250,170 | 508,681 → 687,330 | +35.1% |
| `Trading_MarketDataConsumer_recvCallback` | 648–708 | 116,700 → 140,430 | +20.3% | 1,225,890 → 1,507,275 | 2,391,720 → 2,868,810 | +19.9% |
| `Trading_MarketOrderBook_addOrder` | 369 | 2,640 → 1,560 | -40.9% | 4,710 → 3,060 | 6,840 → 4,680 | -31.6% |
| `Trading_MarketOrderBook_removeOrder` | 272 | 5,370 → 5,280 | -1.7% | 7,560 → 7,560 | 9,900 → 10,560 | +6.7% |
| `Trading_MarketOrderBook_updateBBO` | 766 | 90 → 90 | +0.0% | 1,110 → 1,110 | 1,950 → 1,860 | -4.6% |
| `Trading_OrderGateway_recvCallback` | 1011–1086 | 69,570 → 69,900 | +0.5% | 943,081 → 913,754 | 1,947,089 → 2,331,089 | +19.7% |
| `Trading_PositionKeeper_addFill` | 564 | 39,210 → 35,250 | -10.1% | 163,770 → 130,590 | 585,150 → 356,310 | -39.1% |
| `Trading_PositionKeeper_updateBBO` | 766 | 330 → 120 | -63.6% | 720 → 570 | 30,210 → 960 | -96.8% |
| `Trading_TCPSocket_send` | 1000 | 450 → 480 | +6.7% | 870 → 900 | 1,170 → 1,320 | +12.8% |
| `Trading_TradeEngine_algoOnOrderBookUpdate_` | 766 | 15,150 → 15,600 | +3.0% | 31,680 → 49,890 | 171,300 → 210,570 | +22.9% |
| `Trading_TradeEngine_algoOnOrderUpdate_` | 1564 | 19,380 → 20,040 | +3.4% | 93,450 → 91,290 | 263,100 → 251,760 | -4.3% |
| `Trading_TradeEngine_algoOnTradeUpdate_` | 282 | 19,410 → 21,240 | +9.4% | 204,960 → 234,510 | 835,110 → 480,510 | -42.5% |

</details>

### Behavior and safeguards

All six simulations returned success. All nine loggers exited cleanly in each run. Ordered payloads matched at send and receive and across trials. Each run recorded 1,000 requests, 1,564 responses (500 accepts, 564 fill reports, 115 cancellations and 385 cancellation rejects), and 1,048 market updates including 282 trades. Sequence numbers were contiguous. All eight final book summaries on both sides and the eight position records plus total P&L matched across runs. No packet drop, gap, assertion or fatal error was reported.

Debug and Release both built. The Debug exchange binary retained the free-slot, layout, FIFO and outbound diagnostic strings. The Release exchange dropped them. A small pool probe verified normal allocation, deallocation and reuse. Both configurations rejected double-free and exhaustion with the expected failure messages. The commands are below.

### Allocation microbenchmark

The repository's existing `release_benchmark` was built separately at A and B. Compare its **ORIGINAL MEMPOOL** line across the two binaries. That line exercises the application's `Common::MemPool` in both builds. The line labeled OPTIMIZED is a different prototype. Its checks differ and it was excluded.

Each invocation uses a 512-slot pool and 100,000 batches of 256 allocations followed by 256 releases. The executable sums the timed calls and divides by 25,600,000, so its integer result is **mean TSC ticks per allocation plus deallocation pair**, despite the executable's “per operation” label. There is no per-call distribution in that output. A standalone warm-up for each variant preceded four measured pairs.

| Pair | First | A | B | Change |
| --- | --- | ---: | ---: | ---: |
| 1 | A | 162 | 120 | -25.9% |
| 2 | B | 157 | 124 | -21.0% |
| 3 | A | 149 | 107 | -28.2% |
| 4 | B | 151 | 106 | -29.8% |
| **Median of trial means** | | 154 | 113.5 | **-26.3%** |

This isolates the pool path. It does not isolate individual logging sites or establish how much of the end-to-end change came from each guard.
## What the flag actually changes

Both binaries are optimized Release builds. CMake already supplies `-O3 -DNDEBUG`. The project's `ASSERT` is an ordinary function. Its arguments are still evaluated in Release, including work such as building a diagnostic string or creating a socket. Replacing it everywhere with standard `assert` would also skip required calls.

The experiment adds nine `#ifndef NDEBUG` guards at the call sites. A disabled log therefore skips string formatting, timestamp conversion and queue writes. No global logger switch was added.

| Path | Work skipped with NDEBUG | Work retained |
| --- | --- | --- |
| Shared memory pool | Layout diagnostic and the repeated free-slot assertion before placement construction | Free-slot search, pool exhaustion, bounds and double-free checks |
| FIFO sequencer | Batch summary and per-request text | Sorting, enqueueing and TTT |
| Matching engine | An extra copy of each outbound response and market update in its own log | Request processing, queue writes, RDTSC and TTT. The order server and publisher still log the sequenced messages |
| Trading client | Two pre-dispatch payload traces and the per-update book/BBO dump | Order and market callbacks, ticker bounds, positions and final book summaries |

The pool's free-slot check duplicates an invariant established by initialization and the search after each allocation. In Release an unexpected violation would be harder to diagnose. The original layout diagnostic is still available in Debug. Socket setup, connection checks, thread creation, risk checks, invalid requests and sequence checks stay active. The separate `OptCommon::OptMemPool` benchmark prototype already had NDEBUG guards. The application continues using `Common::MemPool`.

**Diagnostic cost.** A missing message is now harder to localize between the matching engine and the publishing thread. Investigators must use the sequenced outbound records and timing tags. The per-update best bid/offer trace also disappears. Use a Debug build when that detail is needed. NDEBUG applies to any build defining it, including typical RelWithDebInfo configurations.

## Measurement design

- **Control A** used `08733ad9b46ee5fe39b90453611cd85aab717802` on local main. The two commits ahead of GitHub main changed only the benchmark prompt.
- **Candidate B** used `e51b1794adba533f4d4db634866938f771244a03` for the C++ change and `9ea8168fc8e7f791149726a77fbbd38fc5a9346d` for report support. Neither build contains the separate block-logging optimization.
- **Hardware** was a Ryzen 3 7335U, four physical cores, eight logical CPUs, about 7.2 GiB RAM, WSL2 Linux 6.18.58.1. Threads were unpinned. Both variants used GCC 15.2, C++20, CMake, Ninja and four build jobs. Builds and runs were serialized.
- **Workload** was one exchange and RANDOM client 5. Seed 5, eight tickers, 500 new orders and 500 cancellation attempts, 20 ms between submissions. Queue capacities stayed at 1,048,576 entries per logger and 262,144 per client or market stream. Loops used the same clock instrumentation, loopback TCP and multicast settings.
- **Timing** used the existing unfenced RDTSC reads. Five 200 ms comparisons against CLOCK_MONOTONIC_RAW measured 2.994153–2.994161 GHz. The notebook uses 2.994181 GHz for approximate conversions. Raw tables use ticks, with nearest-rank P50/P95/P99. For each percentile the summary takes the median of the three run values per variant. Percentage change is 100 × (B − A) / A. A negative value indicates a reduction.
- **Scope** is the matching engine's `processClientRequest` call. Its timer begins after the incoming request log and ends before advancing the queue. Nested order-book operations, instrumentation and output queue work occur inside it. It excludes the trip over the network. Nested timings overlap. Startup sleeps, submission pacing and shutdown time make elapsed launcher time unsuitable for this comparison.
- **Order** was A1, B1, B2, A2, A3, B3. Each trial used a fresh process and log directory. The initial pair used `scripts/run_local.sh` from the same checkout, with each set of binaries saved before the next build. Replays used the same launcher from log-directory creation onward with those saved binaries. No requests were discarded as warm-up. The launcher has a startup delay before orders begin.

### Reading the HTML

The report uses A1 and B1, selected before the other pairs completed. Its table compares all 24 unfiltered RDTSC series. The 43 interactive charts show B1 only, with 24 functions and 19 TTT hops. The renderer removes duplicates and nonpositive durations, then keeps values strictly between the 1st and 99th percentiles for each plot. The trailing mean spans 1% of retained samples, rounded down with a minimum of one.

TTT charts subtract adjacent timestamps from two merged stages and keep positive differences ending at the destination. They can include consecutive destination events. Without per-order correlation IDs they are timing estimates. Socket callback counts can vary with batching even when all business messages agree.

## Reproduce from the experiment branch

Use a quiet WSL session. Stop other simulators on the same ports first. The commands below create two fresh worktrees and save the printed run paths so the renderer never has to guess which runs to compare. Source paths are embedded in diagnostics, so path length can change file sizes. Both worktrees below use equally long paths.

```bash
set -euo pipefail
scratch=$(mktemp -d)
git worktree add --detach "$scratch/A" 08733ad
git worktree add --detach "$scratch/B" 9ea8168
for variant in A B; do
  dir="$scratch/$variant"
  cmake -S "$dir" -B "$dir/cmake-build-release" -G Ninja -DCMAKE_BUILD_TYPE=Release
  cmake --build "$dir/cmake-build-release" -j4
done

for trial in A1 B1 B2 A2 A3 B3; do
  (cd "$scratch/${trial:0:1}" && bash scripts/run_local.sh) | tee "$scratch/$trial.txt"
  sed -n 's/^Finished. Logs in //p' "$scratch/$trial.txt" > "$scratch/$trial.path"
  test -d "$(cat "$scratch/$trial.path")"
done

for trial in Awarm Bwarm A1 B1 B2 A2 A3 B3 B4 A4; do
  mkdir "$scratch/pool-$trial"
  (cd "$scratch/pool-$trial" && "$scratch/${trial:0:1}/cmake-build-release/benchmarks/release_benchmark")
done

uv run --no-project --python 3.12 --with pandas==2.2.3 --with plotly==7.3.0 \
  python scripts/notebook_report.py "$(cat "$scratch/B1.path")" \
  --baseline "$(cat "$scratch/A1.path")" --client 5
```

The report filename in this branch has the prefix `ndebug-`. The reproduction command uses Python 3.12 for pandas wheel compatibility. The HTML footer records the original rendering environment. Keep the worktrees until validation is complete. Then use `git worktree remove "$scratch/A"` and `git worktree remove "$scratch/B"`. Clean only the temporary files produced by this experiment.

<details>
<summary>Verify business outputs and raw request percentiles before removing the logs</summary>

Run this in the same Bash session. It checks the nine component logs and two console captures per trial. Wire wrappers, file locations and timestamps are excluded from payload comparison. The final book comparison covers the logged per-level summaries. Individual queue positions are outside its scope.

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
    times = sorted(series['RDTSC', 'Exchange_MatchingEngine_processClientRequest'])
    assert len(times) == 1000
    print(path.name, total, [times[k - 1] for k in (500, 950, 990)])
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
<summary>Repeat the allocator checks in Debug and Release</summary>

With the same `scratch` directory, run this from the candidate's repository root. Failure is expected only for the last two invocations of each build. This pool searches for a free slot after every allocation, so filling the last slot triggers its exhaustion check.

```bash
cat > "$scratch/probe.cpp" <<'CPP'
#include "common/mem_pool.h"
#include <string_view>
int main(int argc, char** argv) {
  Common::MemPool<int> pool(3);
  auto a = pool.allocate(41);
  auto b = pool.allocate(42);
  if (*a != 41 || *b != 42 || a == b) return 2;
  if (argc == 2 && std::string_view(argv[1]) == "full") pool.allocate(43);
  pool.deallocate(a);
  if (argc == 2 && std::string_view(argv[1]) == "double") pool.deallocate(a);
  auto c = pool.allocate(43);
  if (*b != 42 || *c != 43) return 2;
  pool.deallocate(b);
  pool.deallocate(c);
  return 0;
}
CPP
for mode in debug release; do
  flags=(-O0)
  if [[ $mode == release ]]; then flags=(-O3 -DNDEBUG); fi
  g++ -std=c++20 -I. "${flags[@]}" "$scratch/probe.cpp" -o "$scratch/probe"
  "$scratch/probe"
  if "$scratch/probe" double >"$scratch/double.txt" 2>&1; then exit 1; fi
  if "$scratch/probe" full >"$scratch/full.txt" 2>&1; then exit 1; fi
  grep 'Expected in-use ObjectBlock' "$scratch/double.txt"
  grep 'Memory Pool out of space' "$scratch/full.txt"
done
```

</details>

## Full implementation patch

The toggles and report support are the only code changes relative to local main. The first commit changes the simulator. The second reuses only the renderer from the earlier logging experiment. The application uses the same logger implementation as the baseline. The evidence commit is excluded so that the report and this document do not recursively appear inside their own patch.

A leading `-` removes a line, `+` adds one and the other lines provide context. Expand each file below or reproduce the combined patch at the repository root.

```bash
git -c diff.suppressBlankEmpty=true diff --no-color --no-ext-diff --find-renames -U3 \
    08733ad9b46ee5fe39b90453611cd85aab717802 9ea8168fc8e7f791149726a77fbbd38fc5a9346d
```

### `common/mem_pool.h`

Keep the first-member layout check and the redundant free-slot check in builds without NDEBUG. The allocation, flag updates, free-slot search, exhaustion check and deallocation checks remain in both builds.

<details>
<summary>Show Git diff for common/mem_pool.h</summary>

```diff
diff --git a/common/mem_pool.h b/common/mem_pool.h
index 0fac66d..09514b9 100644
--- a/common/mem_pool.h
+++ b/common/mem_pool.h
@@ -10,13 +10,18 @@ template <typename T>
 class MemPool final {
  public:
   explicit MemPool(std::size_t num_elems) : store_(num_elems, {T(), true}) /* pre-allocation of vector storage. */ {
+#ifndef NDEBUG
     ASSERT(reinterpret_cast<const ObjectBlock*>(&(store_[0].object_)) == &(store_[0]), "T object should be first member of ObjectBlock.");
+#endif
   }

   template <typename... Args>
   T* allocate(Args... args) noexcept {
     auto obj_block = &(store_[next_free_index_]);
+    // updateNextFreeIndex already selects a free slot or fails on exhaustion.
+#ifndef NDEBUG
     ASSERT(obj_block->is_free_, "Expected free ObjectBlock at index:" + std::to_string(next_free_index_));
+#endif
     T* ret = &(obj_block->object_);
     ret = new (ret) T(args...);  // placement new.
     obj_block->is_free_ = false;
```

</details>

### `exchange/matcher/matching_engine.h`

Skip formatting the two outbound messages before the queue write. The order server and publisher still record each payload with its sequence number.

<details>
<summary>Show Git diff for exchange/matcher/matching_engine.h</summary>

```diff
diff --git a/exchange/matcher/matching_engine.h b/exchange/matcher/matching_engine.h
index c0637ae..3b75693 100644
--- a/exchange/matcher/matching_engine.h
+++ b/exchange/matcher/matching_engine.h
@@ -48,7 +48,10 @@ class MatchingEngine final {
   }

   auto sendClientResponse(const MEClientResponse* client_response) noexcept {
+    // The order server logs the response with its wire sequence number.
+#ifndef NDEBUG
     logger_.log("%:% %() % Sending %\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str_), client_response->toString());
+#endif
     auto next_write = outgoing_ogw_responses_->getNextToWriteTo();
     *next_write = std::move(*client_response);
     outgoing_ogw_responses_->updateWriteIndex();
@@ -56,7 +59,10 @@ class MatchingEngine final {
   }

   auto sendMarketUpdate(const MEMarketUpdate* market_update) noexcept {
+    // The market data publisher records the sequenced update.
+#ifndef NDEBUG
     logger_.log("%:% %() % Sending %\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str_), market_update->toString());
+#endif
     auto next_write = outgoing_md_updates_->getNextToWriteTo();
     *next_write = *market_update;
     outgoing_md_updates_->updateWriteIndex();
```

</details>

### `exchange/order_server/fifo_sequencer.h`

Skip the batch and FIFO trace text while preserving timestamp sorting, publishing and TTT measurements.

<details>
<summary>Show Git diff for exchange/order_server/fifo_sequencer.h</summary>

```diff
diff --git a/exchange/order_server/fifo_sequencer.h b/exchange/order_server/fifo_sequencer.h
index 6329f7e..6b4bbc7 100644
--- a/exchange/order_server/fifo_sequencer.h
+++ b/exchange/order_server/fifo_sequencer.h
@@ -41,15 +41,19 @@ namespace Exchange {
       if (!pending_size_) [[unlikely]]
         return;

+#ifndef NDEBUG
       logger_->log("%:% %() % Processing % requests.\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str_), pending_size_);
+#endif

       std::sort(pending_client_requests_.begin(), pending_client_requests_.begin() + pending_size_);

       for (size_t i = 0; i < pending_size_; ++i) {
         const auto &client_request = pending_client_requests_.at(i);

+#ifndef NDEBUG
         logger_->log("%:% %() % Writing RX:% Req:% to FIFO.\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str_),
                      client_request.recv_time_, client_request.request_.toString());
+#endif

         auto next_write = incoming_requests_->getNextToWriteTo();
         // push_back() is not thread-safe and it allocates memory dinamically
```

</details>

### `scripts/notebook_report.py`

Load a second run with the optional --baseline argument. Compare raw nearest-rank percentiles before filtering the candidate plots. The report can still be generated from a single run.

<details>
<summary>Show Git diff for scripts/notebook_report.py</summary>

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

### `trading/strategy/market_order_book.cpp`

Avoid rendering an extra book update and best bid/offer string after each BBO update. Continue updating the BBO and notifying the strategy.

<details>
<summary>Show Git diff for trading/strategy/market_order_book.cpp</summary>

```diff
diff --git a/trading/strategy/market_order_book.cpp b/trading/strategy/market_order_book.cpp
index a8271c4..f5d6444 100644
--- a/trading/strategy/market_order_book.cpp
+++ b/trading/strategy/market_order_book.cpp
@@ -86,8 +86,10 @@ namespace Trading {
     updateBBO(bid_updated, ask_updated);
     END_MEASURE(Trading_MarketOrderBook_updateBBO, (*logger_));

+#ifndef NDEBUG
     logger_->log("%:% %() % % %", __FILE__, __LINE__, __FUNCTION__,
                  Common::getCurrentTimeStr(&time_str_), market_update->toString(), bbo_.toString());
+#endif

     // it notifies the TradeEngine engine that the order book was updated
     trade_engine_->onOrderBookUpdate(market_update->ticker_id_, market_update->price_, market_update->side_, this);
```

</details>

### `trading/strategy/trade_engine.cpp`

Drop only the two pre-dispatch traces. Keep the callbacks, queue advances, ticker bounds check and timestamp updates.

<details>
<summary>Show Git diff for trading/strategy/trade_engine.cpp</summary>

```diff
diff --git a/trading/strategy/trade_engine.cpp b/trading/strategy/trade_engine.cpp
index 33a4fec..c6e222a 100644
--- a/trading/strategy/trade_engine.cpp
+++ b/trading/strategy/trade_engine.cpp
@@ -76,8 +76,10 @@ namespace Trading {
     while (run_) {
       for (auto client_response = incoming_ogw_responses_->getNextToRead(); client_response; client_response = incoming_ogw_responses_->getNextToRead()) {
         TTT_MEASURE(T9t_TradeEngine_LFQueue_read, logger_);
+#ifndef NDEBUG
         logger_.log("%:% %() % Processing %\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str_),
                     client_response->toString().c_str());
+#endif
         onOrderUpdate(client_response);
         incoming_ogw_responses_->updateReadIndex();
         last_event_time_ = Common::getCurrentNanos();
@@ -85,8 +87,10 @@ namespace Trading {

       for (auto market_update = incoming_md_updates_->getNextToRead(); market_update; market_update = incoming_md_updates_->getNextToRead()) {
         TTT_MEASURE(T9_TradeEngine_LFQueue_read, logger_);
+#ifndef NDEBUG
         logger_.log("%:% %() % Processing %\n", __FILE__, __LINE__, __FUNCTION__, Common::getCurrentTimeStr(&time_str_),
                     market_update->toString().c_str());
+#endif
         ASSERT(market_update->ticker_id_ < ticker_order_book_.size(),
                "Unknown ticker-id on update:" + market_update->toString());
         ticker_order_book_[market_update->ticker_id_]->onMarketUpdate(market_update);
```

</details>
