# CPU affinity on a four-core WSL workstation

[Offline report and 43 charts](../reports/affinity-performance-run-Uh202QXM-client-5.html) · [Full Git patch](#full-implementation-patch) · [Reproduce the comparison](#reproduce-the-comparison) · [Protocol](../prompts/benchmarks.md)

**For trading while using this laptop, start with `pair`.** On the `affinity_benchmark` branch, run the following from the repository root.

```bash
python3 scripts/run_affinity.py pair --keep-awake
```

The command builds Release, starts the exchange and RANDOM client 5, prints the exact log directory, then shuts both down. The CPU masks apply only to this launch. Windows can turn the screen off. To allow the scheduler to use all available CPUs while keeping the same sleep protection, use `python3 scripts/run_affinity.py default --keep-awake`.

The pair pins the matcher to logical CPU 6 and the order server to 4. It kept both logical CPUs of WSL core 0 outside the simulator. Its median P99 acknowledgement time was **12.47 ms**, compared with 14.11 ms under default scheduling (-11.7%). CPU 0's median P99 wake delay was **1.14 ms**, compared with 6.61 ms (-82.8%). Lower is better for both. These results cover nine validated simulations. Two damaged runs are discussed under [excluded trials](#excluded-trials).

**The trade-off.** Default scheduling had the fastest typical acknowledgement, with P50 at 1.55 ms versus 1.73 ms for the pair (+11.6%). It also had a slightly lower P95. For interactive use I would choose the pair because it reduced both measured P99 delays while leaving CPUs 0 and 1 available. For median latency alone, use the default profile.

**Why pin both.** Among the profiles leaving CPU 0 and its sibling available, the pair had the lower median acknowledgement P99 (12.47 vs 13.37 ms) and timer P99 (1.14 vs 1.26 ms). Pinning just the matcher did better on the short queue hop, with a P99 of 0.035 ms compared with 0.172 ms for the pair. That advantage did not carry through the complete client path. The pair's worst individual timer delay reached 25.67 ms, so occasional stalls are still possible.

**How much confidence to place in it.** The control reached a 4.27 ms acknowledgement P99 in one run. Host load and scheduling matter, and three clean runs are a small sample. As a sensitivity check, including the two-pin run with damaged diagnostics would put its median acknowledgement P99 at about 12.70 ms and its wake P99 at about 1.28 ms. The small difference in wake delay between pinned profiles can reverse. Treat this as a workstation starting point. Repeat the comparison with a typical desktop workload and independently logged client events before drawing a stronger conclusion.

## Results across the three profiles

A is default scheduling, B pins the matcher, and C pins the matcher and order server. Values are the median of each per-run percentile. Lower values are better. Changes compare P99 with A.

| Metric | Default | Matcher | Pair | B vs A | C vs A |
| --- | ---: | ---: | ---: | ---: | ---: |
| Acknowledgement P50 (ms) | 1.547 | 2.037 | 1.727 | – | – |
| Acknowledgement P95 (ms) | 7.489 | 9.741 | 7.578 | – | – |
| Acknowledgement P99 (ms) | 14.115 | 13.371 | 12.469 | -5.3% | -11.7% |
| CPU 0 wake delay P50 (ms) | 0.099 | 0.105 | 0.103 | – | – |
| CPU 0 wake delay P95 (ms) | 1.283 | 0.233 | 0.243 | – | – |
| CPU 0 wake delay P99 (ms) | 6.612 | 1.259 | 1.139 | -81.0% | -82.8% |
| Matcher queue P50 (ms) | 0.005 | 0.005 | 0.005 | – | – |
| Matcher queue P95 (ms) | 0.933 | 0.007 | 0.009 | – | – |
| Matcher queue P99 (ms) | 4.045 | 0.035 | 0.172 | -99.1% | -95.8% |
| Matching function P50 (ticks) | 270,390 | 233,160 | 205,500 | – | – |
| Matching function P95 (ticks) | 3,117,630 | 1,852,680 | 1,713,090 | – | – |
| Matching function P99 (ticks) | 9,606,781 | 9,491,969 | 3,633,061 | -1.2% | -62.2% |

Estimated active logical CPUs during the ten-second sampling window were 7.00 for Default, 5.98 for Matcher, 5.98 for Pair.


### Individual trials

The table follows execution order. Trial labels retain the original attempt numbers, including gaps where a trial failed validation. Each latency cell gives **P50 / P95 / P99**. Each accepted trial has 1,000 acknowledgements, 1,000 queue transfers and 1,000 matching calls. N is the number of wake-ups in the submission window.

| Trial | Run ID | Ack (ms) | Wake (ms) | Queue (ms) | Matcher (ticks) | N | Busy CPUs |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| A1 | `run-ZSUJDnlc` | 2.473 / 9.242 / 14.115 | 0.102 / 2.707 / 6.920 | 0.005 / 0.933 / 4.045 | 270,390 / 3,170,310 / 9,606,781 | 2056 | 6.98 |
| B1 | `run-QO2uWDSJ` | 2.646 / 9.942 / 14.862 | 0.123 / 0.554 / 1.792 | 0.005 / 0.044 / 0.816 | 233,160 / 2,044,800 / 13,290,599 | 2033 | 5.98 |
| C2 | `run-Uh202QXM` | 1.463 / 6.898 / 12.469 | 0.105 / 0.298 / 1.421 | 0.005 / 0.009 / 0.172 | 220,890 / 2,030,610 / 4,198,680 | 2024 | 5.98 |
| B2 | `run-DxELHPOH` | 1.995 / 8.092 / 12.503 | 0.105 / 0.200 / 1.095 | 0.005 / 0.007 / 0.029 | 224,160 / 1,797,871 / 9,491,969 | 2018 | 5.98 |
| B3 | `run-TK55YlZN` | 2.037 / 9.741 / 13.371 | 0.103 / 0.233 / 1.259 | 0.005 / 0.006 / 0.035 | 242,340 / 1,852,680 / 6,482,999 | 2022 | 5.98 |
| C3 | `run-ftAIUpvm` | 1.727 / 7.578 / 10.379 | 0.103 / 0.243 / 1.139 | 0.005 / 0.010 / 0.136 | 205,380 / 1,713,090 / 3,633,061 | 2017 | 5.98 |
| A3 | `run-FgTr2lRg` | 1.345 / 2.681 / 4.271 | 0.082 / 0.470 / 2.759 | 0.005 / 0.009 / 0.364 | 240,570 / 2,294,280 / 3,540,795 | 2021 | 7.00 |
| C4 | `run-s8JBLjwE` | 1.861 / 7.861 / 12.935 | 0.101 / 0.208 / 1.039 | 0.005 / 0.007 / 0.209 | 205,500 / 1,712,566 / 3,371,311 | 2017 | 5.98 |
| A4 | `run-9OVgcGXE` | 1.547 / 7.489 / 26.837 | 0.099 / 1.283 / 6.612 | 0.005 / 1.309 / 5.080 | 309,480 / 3,117,630 / 12,337,246 | 2020 | 7.01 |

<details>
<summary>All unfiltered RDTSC functions</summary>

Times are median per-run P50 / P95 / P99 in raw ticks. N is the per-run count or range. Socket batching can change invocation counts while the message totals remain identical. The last two columns compare the P99 with default scheduling.

| Function | N | Default | Matcher | Pair | B vs A | C vs A |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `Exchange_FIFOSequencer_addClientRequest` | 1000 | 750 / 1,470 / 1,830 | 540 / 1,170 / 1,650 | 750 / 1,410 / 1,920 | -9.8% | +4.9% |
| `Exchange_FIFOSequencer_sequenceAndPublish` | 999–1000 | 51,270 / 68,970 / 158,760 | 49,530 / 66,000 / 136,350 | 49,590 / 70,620 / 118,320 | -14.1% | -25.5% |
| `Exchange_MEOrderBook_add` | 500 | 447,750 / 4,141,799 / 12,563,070 | 354,000 / 3,443,881 / 12,899,520 | 354,510 / 2,319,690 / 4,521,270 | +2.7% | -64.0% |
| `Exchange_MEOrderBook_addOrder` | 369 | 2,370 / 4,080 / 6,690 | 2,250 / 3,660 / 4,410 | 2,160 / 3,540 / 4,170 | -34.1% | -37.7% |
| `Exchange_MEOrderBook_cancel` | 500 | 70,050 / 652,140 / 2,134,440 | 67,860 / 341,791 / 776,310 | 61,770 / 373,470 / 713,010 | -63.6% | -66.6% |
| `Exchange_MEOrderBook_checkForMatch` | 500 | 3,270 / 2,780,401 / 5,092,649 | 2,730 / 2,641,080 / 11,601,631 | 2,760 / 2,130,781 / 4,225,469 | +127.8% | -17.0% |
| `Exchange_MEOrderBook_match` | 282 | 705,660 / 2,311,875 / 5,500,289 | 584,220 / 2,479,680 / 10,964,761 | 561,240 / 1,754,491 / 6,844,260 | +99.3% | +24.4% |
| `Exchange_MEOrderBook_removeOrder` | 272 | 5,190 / 7,680 / 8,670 | 4,470 / 6,960 / 10,410 | 4,590 / 6,450 / 8,640 | +20.1% | -0.3% |
| `Exchange_MatchingEngine_processClientRequest` | 1000 | 270,390 / 3,117,630 / 9,606,781 | 233,160 / 1,852,680 / 9,491,969 | 205,500 / 1,713,090 / 3,633,061 | -1.2% | -62.2% |
| `Exchange_McastSocket_send` | 1048 | 960 / 2,100 / 3,390 | 1,260 / 2,160 / 2,910 | 840 / 1,680 / 2,430 | -14.2% | -28.3% |
| `Exchange_TCPSocket_send` | 1564 | 450 / 930 / 1,680 | 450 / 780 / 1,230 | 420 / 750 / 1,200 | -26.8% | -28.6% |
| `Trading_FeatureEngine_onOrderBookUpdate` | 766 | 17,310 / 44,370 / 213,420 | 16,860 / 28,950 / 98,670 | 16,650 / 27,810 / 95,909 | -53.8% | -55.1% |
| `Trading_FeatureEngine_onTradeUpdate` | 282 | 21,030 / 200,100 / 499,410 | 20,010 / 105,510 / 395,340 | 19,320 / 112,980 / 448,260 | -20.8% | -10.2% |
| `Trading_MarketDataConsumer_recvCallback` | 672–718 | 147,240 / 1,236,735 / 3,423,360 | 101,460 / 1,167,900 / 8,676,676 | 93,030 / 1,333,320 / 13,568,940 | +153.5% | +296.4% |
| `Trading_MarketOrderBook_addOrder` | 369 | 2,670 / 4,350 / 5,790 | 2,520 / 4,200 / 5,190 | 2,370 / 4,410 / 5,850 | -10.4% | +1.0% |
| `Trading_MarketOrderBook_removeOrder` | 272 | 5,250 / 8,190 / 13,440 | 4,590 / 6,420 / 10,590 | 4,680 / 6,600 / 8,040 | -21.2% | -40.2% |
| `Trading_MarketOrderBook_updateBBO` | 766 | 90 / 1,230 / 2,220 | 90 / 1,140 / 1,800 | 90 / 1,020 / 1,890 | -18.9% | -14.9% |
| `Trading_OrderGateway_recvCallback` | 1059–1094 | 70,950 / 993,780 / 1,927,531 | 65,790 / 721,891 / 5,087,730 | 65,280 / 654,480 / 10,496,400 | +164.0% | +444.6% |
| `Trading_PositionKeeper_addFill` | 564 | 41,370 / 182,580 / 568,980 | 36,180 / 109,680 / 371,400 | 33,900 / 105,390 / 371,610 | -34.7% | -34.7% |
| `Trading_PositionKeeper_updateBBO` | 766 | 330 / 780 / 38,430 | 330 / 720 / 990 | 330 / 660 / 2,700 | -97.4% | -93.0% |
| `Trading_TCPSocket_send` | 1000 | 480 / 840 / 1,590 | 420 / 780 / 1,260 | 420 / 840 / 1,380 | -20.8% | -13.2% |
| `Trading_TradeEngine_algoOnOrderBookUpdate_` | 766 | 15,090 / 34,590 / 180,825 | 14,670 / 25,290 / 85,860 | 14,490 / 21,810 / 45,240 | -52.5% | -75.0% |
| `Trading_TradeEngine_algoOnOrderUpdate_` | 1564 | 19,260 / 78,030 / 314,220 | 18,840 / 52,830 / 140,670 | 18,540 / 57,090 / 234,570 | -55.2% | -25.3% |
| `Trading_TradeEngine_algoOnTradeUpdate_` | 282 | 19,350 / 182,279 / 464,610 | 18,540 / 154,170 / 386,280 | 18,000 / 70,860 / 256,110 | -16.9% | -44.9% |

</details>

## What passed and what failed

For every **accepted** trial, the exchange and client exited successfully, nine loggers shut down, and nine nonempty application logs plus two console captures were present. There were 24 RDTSC series and 18 TTT tags. All 18 task masks matched the selected profile at both snapshots. No sequence errors, packet drops or assertions were reported. The checks compared ordered payloads separately for each stream.

- 1,000 requests at the gateway matched the requests processed by the matching engine.
- All 1,564 responses matched the gateway, client processing and strategy records. They comprised 500 acceptances, 564 fill reports, 115 cancellations and 385 cancellation rejects.
- The publisher and consumer agreed on 1,048 updates. The strategy saw 282 trades and 766 book updates, with the expected ticker, price and side.
- Both sets of eight final book summaries, per-ticker position records and total P&L matched the control across accepted trials. These are price-level summaries. Individual resting queue positions are outside the check.

### Excluded trials

The analysis accepted the first three runs per profile passing the same integrity checks. No latency threshold was used to exclude results. The following runs are excluded from all aggregate tables and plots.

- **C1** (`run-l9erp0NI`) contained three NUL bytes and interleaved messages in `trading_engine_5.log`. Complete exchange, gateway and consumer payloads, final book and position summaries still matched. All 1,000 request and non-fill response markers could be paired, giving an indicative acknowledgement P99 of **30.984 ms** and wake P99 of **2.823 ms**. Those numbers are retained here because discarding a slow run can bias the result.
- **A2** (`run-dAi4O1xJ`) also matched on the independent request, response and market-data streams. Its client log contained 1,013 T10 markers for 1,000 requests, inconsistent response counts and damaged final summaries. It could not supply a trustworthy acknowledgement percentile.

RANDOM submits orders from the main thread while the trade engine logs responses on its own thread. They share a logger and timestamp scratch space. The logging queue has a single non-atomic write index. This is consistent with the observed interleaving. The precise cause was not proven. Since a control also failed, the evidence does not justify blaming affinity alone. This branch leaves the logging path unchanged to keep the comparison focused. The timing tool rejects these damaged logs. A separate concurrency fix and a repeat with independent logging per producer would help establish reliability.

The launcher rejected an insufficient six-logical-CPU allocation spanning only three cores. Valid parsing tests covered 0, 4, 6, 1023 and an unset CPU option. Invalid, negative, overflow and 1024 values were rejected. Windows acknowledged activation and release in each run. A dummy launcher also confirmed release on nonzero exit, Ctrl+C and termination. These tests verified API responses and cleanup. They did not test closing a lid or suspending the host.

### Reading the HTML

The top panel compares the three profiles over the nine accepted runs. Each bar uses the median per-run P99. Expand the panel for individual run IDs. The notebook table below compares the first valid baseline (A1) to the first valid pair run (C2). Within that two-run table, A means baseline and B means charted candidate. All 24 rows use unfiltered observations. The graphs show only the charted candidate.

The 43 interactive plots cover 24 internal functions and 19 timestamp hops. The renderer removes duplicates and nonpositive durations, keeps values strictly between the 1st and 99th percentiles and overlays a trailing mean over 1% of retained observations, rounded down with a minimum of one. The notebook hop plots use adjacent timestamp differences ending at the destination, which may include consecutive destination events. They are estimates. The top panel uses the explicit matching checks above. All nine profile rows, the per-profile medians and both sides of the raw table were checked against the logs. Offline Chromium rendered 43 charts with 86 traces.

## What is pinned

This WSL2 guest reports four cores and eight logical CPUs. Linux groups the sibling IDs as `0,1`, `2,3`, `4,5` and `6,7`. The launcher reads package and core IDs under `/sys/devices/system/cpu` and intersects those groups with the CPUs available to the caller. The numbers below apply to this machine.

| Profile | Matching engine | Order server | Other simulator threads | Left outside simulator |
| --- | --- | --- | --- | --- |
| A · `default` | inherited | inherited | 0–7 | none |
| B · `matcher` | 6 | shared | 2–5, 7 | 0, 1 |
| C · `pair` | 6 | 4 | 2, 3, 5, 7 | 0, 1 |

The matcher consumes queued orders and produces responses. The order server handles both directions of the TCP connection. These roles sit on the request and acknowledgement path. Pinning them can reduce migration and competition for their logical CPUs. The seven active workers still have to share six logical CPUs in B and C, so another stage can become slower. The test compares complete placement policies. It does not isolate the benefit of leaving one core free from the benefit of pinning the matcher.

Each run had 10 exchange threads and eight client threads. The launcher sets the shared mask before the child processes start. The matching engine and optionally the order server use the project's existing pthread affinity helper to select their individual CPUs. The normal launcher still works with no pins. Each pinned CPU has an SMT sibling available to the other workers. Linux and Windows can schedule unrelated work on any available processor. WSL affinity cannot guarantee ownership of a host physical core.

There are no changes to boot arguments, services, real-time priorities, Windows CPU settings or power plans. The launcher rejects configurations with fewer than four visible cores or fewer than four logical CPUs left for the shared pool. These are conservative defaults for this workload. The default profile inherits the caller's mask and works with a smaller allocation.

### Sleep and responsiveness

The optional `--keep-awake` switch runs a PowerShell helper through WSL. It calls [Microsoft's SetThreadExecutionState](https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-setthreadexecutionstate) with `ES_CONTINUOUS | ES_SYSTEM_REQUIRED` and clears the request when its input pipe closes. The launcher checks both the start and release responses. It leaves the display timer alone. Closing the lid, choosing Sleep, or reaching a critical battery level can still suspend the machine. Leave the lid open and use AC power for long tests. Omit the switch to run without Windows integration.

The timer probe is a proxy for how promptly WSL schedules another task. It cannot measure the responsiveness of a Windows GUI, battery drain or thermal throttling. Even the restricted modes can sustain close to six logical CPUs of work. The sleep guard prevents idle sleep during the run and does not keep the laptop awake afterwards.

## Experiment design

- **Control.** Started from local `main` at `08733ad9b46ee5fe39b90453611cd85aab717802`. GitHub main was `bd82f2598e224df01007efccf93dd75a9136ecd3`. The difference consisted of `prompts/benchmarks.md`. The baseline used those unmodified application binaries. Only the measurement wrapper and the Windows wake request were applied around them.
- **Candidate.** `71526e20ca4447dadfdb7649cda1b7530d10930d` adds opt-in placement and the sleep guard. `0c35b99fd8b602e65a31d8c8112b522ad159bc3b` adds measurement and reporting support. Both pinned profiles used the same binaries. The rebuilt trading client compared byte for byte equal to the baseline client. The earlier logging, NDEBUG and CRTP experiments are absent.
- **Host.** AMD Ryzen 3 7335U, 4 cores, 8 logical CPUs, 7.2 GiB RAM, WSL2 Linux 6.18.58.1, Windows PowerShell 5.1. GCC 15.2, C++20, CMake 4.2.3, Ninja 1.13.2, Release with `-O3 -DNDEBUG` and four build jobs.
- **Workload.** One exchange and RANDOM client 5 on loopback, seed 5, eight tickers, 500 new orders and 500 cancellation attempts. The client waits 20 ms between submissions. Client and market queues hold 262,144 entries each. Each logger has a 1,048,576-element queue. All simulations ran one at a time with the existing startup delay. All orders count, including the first.
- **Trial order.** A1 B1 C1, C2 A2 B2, B3 C3 A3. Each profile occupied each position once. The launcher ran in a fresh log directory per process. Subsequent control trials reused saved baseline binaries with the same launcher from log-directory creation onward. The previous trial had to exit before the next one could use its ports. The extra trials C4 and A4 replaced rejected C1 and A2. Replacements ran after the planned sequence, so the accepted subset no longer perfectly balances execution order. The launcher gained interrupt cleanup during testing. The masks and timed code stayed the same.
- **Primary metric.** Minimize P99 request-to-acknowledgement latency among profiles that keep a sibling pair outside the simulator and improve the wake-up P99 over A. The shorter matcher queue and lower CPU use are supporting evidence. A reduction in one function's execution time alone would not justify pinning.
- **Acknowledgement timing.** For this single client, pair each T10 after request publication with T9t for its non-fill response. Match FIFO order, ticker, client order ID and expected response type. Exclude the 564 independent fill reports. Repeated cancellations use their occurrence order. This estimates the client round trip and excludes processing after the client reads the response. It includes queue delays and networking. The timestamps are wall-clock values with no global correlation ID.
- **Queue timing.** Subtract T2 immediately before order-server publication from T3 at matching-engine dequeue, in verified FIFO order. This includes the overhead of emitting the T2 marker. Both timing measures use raw nanosecond timestamps. The matching engine's existing unfenced RDTSC timer measures `processClientRequest` after dequeue and input logging. Raw values are TSC ticks. Five 200 ms checks against `CLOCK_MONOTONIC_RAW` gave 2.994137–2.994156 GHz. The notebook uses 2.994181 GHz for approximate conversions.
- **Wake delay.** A separate Python process launches the command, then restricts only itself to CPU 0. It schedules 10 ms deadlines on a monotonic clock, records lateness when it wakes and skips missed periods. The analysis keeps wake-ups from the first through last T10. The measurement includes Python and timer overhead. A long stall can skip multiple periods, so the sample count varies.
- **Placement and load.** During trading, two snapshots roughly ten seconds apart checked all 18 task masks in `/proc/PID/task/TID/status`. Thread CPU time came from the first field of `schedstat`. Total CPU seconds divided by the nominal ten-second interval estimates busy logical CPUs. This excludes the wake probe, Windows helper, terminal, build and unrelated work.
- **Statistics.** Within each run, take the nearest-rank value at `ceil(p × N)` without trimming the tails. Summaries use the median of the three run-level statistics for each profile. Percentage change is `100 × (candidate − control) / control`. Three trials reveal some variation but do not establish statistical significance.

## Reproduce the comparison

Run this from the repository root on `affinity_benchmark`. Use one Bash session with no other simulators on the loopback ports. The probe and analysis tools use Python 3.10 or newer. For the same Windows sleep handling, run under WSL with PowerShell interop. The validation code below uses Python assertions, so leave optimization off.

The commands extract two disposable source trees with equally long paths, copy only the launcher helpers to the old tree, and compile both versions. The diagnostic output includes source paths. Absolute log sizes can vary between checkouts.

```bash
set -euo pipefail
scratch=$(mktemp -d)
mkdir "$scratch"/{A,B,selected}
git archive 08733ad9b46ee5fe39b90453611cd85aab717802 | tar -x -C "$scratch/A"
git archive 0c35b99fd8b602e65a31d8c8112b522ad159bc3b | tar -x -C "$scratch/B"
cp "$scratch/B/scripts/"{run_affinity.py,keep_awake.ps1} "$scratch/A/scripts/"
for v in A B; do
  src="$scratch/$v"
  cmake -S "$src" -B "$src/cmake-build-release" -G Ninja -DCMAKE_BUILD_TYPE=Release
  cmake --build "$src/cmake-build-release" -j4
done
```

<details>
<summary>Save the message, final state and timing checks</summary>

```bash
cat > "$scratch/check.py" <<'PY'
from collections import Counter, defaultdict
from pathlib import Path
import re
import sys


def validate(path):
    logs = {p.stem: p.read_text() for p in path.glob('*.log')}
    assert len(logs) == 11 and all(logs.values())
    assert all(chr(0) not in line for line in logs.values()), 'NUL in application log'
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
    assert payload(trader, 'Processing MEClientResponse', 'MEClientResponse') == responses
    assert payload(trader, 'Sending MEClientRequest', 'MEClientRequest') == requests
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
    print(path.name, total, "bytes checked")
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

Run the series below. The CSV observer starts the launcher before applying its own CPU 0 mask. Standard error captures the simulator console. Keep each rejected run and its validation failure separate from the selected trials until the comparison is verified.

```bash
run_affinity_trial() {
  local label=$1 profile variant=B
  case "$label" in
    A*) profile=default; variant=A ;;
    B*) profile=matcher ;;
    C*) profile=pair ;;
    *) return 1 ;;
  esac
  test ! -e "$scratch/$label.txt" || return 1
  python3 benchmarks/affinity_probe.py 0 \
    python3 "$scratch/$variant/scripts/run_affinity.py" "$profile" --keep-awake \
    > "$scratch/$label.csv" 2> "$scratch/$label.txt"
  grep -q 'Windows idle-sleep request released' "$scratch/$label.txt"
  sed -n 's/^Finished. Logs in //p' "$scratch/$label.txt" > "$scratch/$label.path"
  test -d "$(cat "$scratch/$label.path")"
}
for id in A1 B1 C1 C2 A2 B2 B3 C3 A3; do
  run_affinity_trial "$id"
done
```

Apply the same checks to each new directory. The loop automatically starts a new trial under a fresh label if a control or candidate fails the checks. Select the first three passing runs of each profile in execution order, without looking at timing ranks. Keep paired CSV and path files together.

```bash
select_affinity_trials() {
  local profile=$1 id n=0 run
  shift
  for id in "$@"; do
    [[ $id == "$profile"* ]] || return 1
    run=$(cat "$scratch/$id.path")
    if python3 "$scratch/check.py" "$run" &&
       python3 benchmarks/affinity_stats.py "$run" "$scratch/$id.csv"; then
      n=$((n+1))
      cp "$scratch/$id.path" "$scratch/selected/$profile$n.path"
      cp "$scratch/$id.csv" "$scratch/selected/$profile$n.csv"
      echo "$id accepted as $profile$n"
      if [[ $n == 3 ]]; then return 0; fi
    else
      echo "$id rejected. Inspect $run before continuing." >&2
    fi
  done
  return 1
}
for profile in A B C; do
  attempts=("$profile"1 "$profile"2 "$profile"3)
  for next in 4 5; do
    if select_affinity_trials "$profile" "${attempts[@]}"; then break; fi
    run_affinity_trial "$profile$next"
    attempts+=("$profile$next")
  done
  select_affinity_trials "$profile" "${attempts[@]}" > "$scratch/$profile-selection.txt"
done
mapfile -t paths < <(cat "$scratch/selected/"{A,B,C}{1,2,3}.path)
python3 "$scratch/check.py" "${paths[@]}"
uv run --no-project --python 3.12 --with pandas==2.2.3 --with plotly==7.3.0 \
  python benchmarks/affinity_report.py "$scratch/selected" pair
```

This example allows up to two replacement attempts per profile. If fewer than three directories pass, stop and inspect the console and validation output. The measured trial order above records when the original replacements ran. The report command writes one new file under `reports/` and refuses to overwrite an existing report. The original run used Python 3.14.10, pandas 2.2.3 and Plotly 7.3.0. The reproduction command requests Python 3.12 for wheel compatibility.

<details>
<summary>Inspect placement during a run and verify the TSC conversion</summary>

The following optional sampler captures CPU eligibility in the third column. The last column is an instantaneous snapshot of the last CPU used. Its argument is the console path, for example `$scratch/B1.txt`. Start it just before the launcher. It checks the process working directory against the run directory printed by the launcher.

```bash
cat > "$scratch/sampling.py" <<'PY'
import os,sys,time
from pathlib import Path
path=Path(sys.argv[1])
for n in range(100):
    if path.exists() and 'Trading/MarketDataConsumer' in path.read_text():
        break
    time.sleep(0.5)
else: sys.exit("Startup not found")
time.sleep(14)
def snapshot():
    for folder in Path('/proc').glob('[0-9]*'):
        try:
            if (folder/'comm').read_text().strip() not in ['exchange_main','trading_main']: continue
            if (folder/'cwd').resolve()!=Path(next(x for x in path.read_text().splitlines() if x.startswith('Logs in '))[8:]):continue
            for tid in (folder/'task').iterdir():
                mask=(tid/'status').read_text().split('Cpus_allowed_list:')[1].split()[0]
                print(folder.name,tid.name,mask,(tid/'schedstat').read_text().split()[0],(tid/'stat').read_text().split()[38],flush=True)
        except (OSError,StopIteration): pass
snapshot()
time.sleep(10)
print('end',flush=True)
snapshot()
PY
python3 "$scratch/sampling.py" "$scratch/B1.txt" > "$scratch/B1.mask" &
```

Each row gives PID, TID, affinity mask, accumulated thread runtime in nanoseconds and most recent CPU. Subtract per-thread values around the `end` marker. To check frequency, run the following outside the timed workload.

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

After verification, clean up only the experiment's temporary directory. The offline report and Markdown require no raw logs.

## Full implementation patch

A leading `+` adds a line and `-` removes one. These blocks cover every changed implementation file, excluding the later evidence commit containing this document and the HTML. The following Git command suppresses the single space on blank context lines. Its output was compared byte for byte with the extracted blocks and checked for reverse application.

```bash
git -c diff.suppressBlankEmpty=true diff --no-color --no-ext-diff --find-renames -U3 \
  08733ad9b46ee5fe39b90453611cd85aab717802 0c35b99fd8b602e65a31d8c8112b522ad159bc3b
```

### `benchmarks/affinity_probe.py`

Measure a separate timer on CPU 0 without passing its pin to the application.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/benchmarks/affinity_probe.py b/benchmarks/affinity_probe.py
new file mode 100644
index 0000000..a8b587e
--- /dev/null
+++ b/benchmarks/affinity_probe.py
@@ -0,0 +1,30 @@
+"""Measure wake-up delay on one CPU while running the supplied command unchanged."""
+import os
+import subprocess
+import sys
+import time
+
+if len(sys.argv) < 3:
+    sys.exit("Usage: python3 benchmarks/affinity_probe.py CPU COMMAND [ARGS...]")
+cpu = int(sys.argv[1])
+if cpu not in os.sched_getaffinity(0):
+    sys.exit("Probe CPU is outside the allowed set")
+
+# Start the command before narrowing this observer's own affinity.
+samples = []
+with subprocess.Popen(sys.argv[2:], stdout=sys.stderr) as child:
+    os.sched_setaffinity(0, {cpu})
+    period = 10_000_000
+    deadline = time.monotonic_ns()
+    while child.poll() is None:
+        deadline += period
+        time.sleep(max(0, deadline - time.monotonic_ns()) / 1e9)
+        late = time.monotonic_ns() - deadline
+        samples.append((time.time_ns(), late))
+        # Skip missed periods instead of manufacturing a burst of catch-up samples.
+        deadline += max(0, late // period) * period
+
+print("epoch_ns,late_ns")
+for timestamp, late in samples:
+    print(timestamp, late, sep=",")
+sys.exit(child.returncode)
```

</details>

### `benchmarks/affinity_report.py`

Build a nine-run comparison and embed it above the existing offline notebook plots.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/benchmarks/affinity_report.py b/benchmarks/affinity_report.py
new file mode 100644
index 0000000..a926707
--- /dev/null
+++ b/benchmarks/affinity_report.py
@@ -0,0 +1,84 @@
+"""Add the workstation comparison to the first pinned run's offline notebook report."""
+import argparse
+from html import escape
+from pathlib import Path
+from statistics import median
+import subprocess
+import sys
+import tempfile
+
+from affinity_stats import measure, percentiles
+
+ROOT = Path(__file__).resolve().parents[1]
+PROFILES = {"A": "Default", "B": "Matcher", "C": "Pair"}
+METRICS = (("ack_ns", "Acknowledgement"), ("wake_ns", "Wake delay"), ("queue_ns", "Matcher queue"))
+
+
+def summary(trials):
+    rows = []
+    for label, profile in PROFILES.items():
+        for i in range(1, 4):
+            key = f"{label}{i}"
+            run = Path((trials / f"{key}.path").read_text().strip())
+            values = measure(run, trials / f"{key}.csv")
+            row = [percentiles(values[tag])[2] / 1e6 for tag, _ in METRICS]
+            rows.append((label, profile, run, row))
+    if len({run.resolve() for _, _, run, _ in rows}) != len(rows):
+        raise ValueError("Expected nine distinct run directories")
+
+    cards = []
+    for column, (_, title) in enumerate(METRICS):
+        bars = []
+        scores = {key: median(row[column] for label, _, _, row in rows if label == key)
+                  for key in PROFILES}
+        scale = max(scores.values()) or 1
+        for key, value in scores.items():
+            width = 100 * value / scale
+            bars.append(f'<div>{PROFILES[key]} <b style="float:right">{value:.3f} ms</b></div>'
+                        f'<div style="background:#e3ecee;margin:3px 0 12px">'
+                        f'<div style="background:#007778;width:{width:.3f}%;height:9px"></div></div>')
+        cards.append(f'<div style="flex:1;min-width:200px"><h3>{title}</h3>{"".join(bars)}</div>')
+
+    body = "".join(f'<tr><th>{profile}</th><td>{escape(run.name)}</td>' +
+                   "".join(f'<td>{value:.3f}</td>' for value in row) + '</tr>'
+                   for _, profile, run, row in rows)
+    headings = "".join(f"<th>{title} (ms)</th>" for _, title in METRICS)
+    return f"""<section id="affinity">
+<h2>CPU affinity · median P99 across three trials</h2>
+<p>Default lets Linux schedule all workers. Matcher leaves the first core available
+and pins the matching engine. Pair also pins the order server on a different core.
+Shorter bars are better. Each panel has its own scale starting at zero.</p>
+<div style="display:flex;flex-wrap:wrap;gap:28px">{''.join(cards)}</div>
+<p>Acknowledgement spans the client request and its non-fill response (T10 to T9t).
+Wake delay measures how late a separate 10 ms timer ran during submissions.
+Matcher queue spans T2 to T3. Each request metric includes 1,000 observations per run.</p>
+<details><summary>All nine P99 results</summary><div style="overflow:auto">
+<table><thead><tr><th>Profile</th><th>Run</th>{headings}</tr></thead><tbody>{body}</tbody></table>
+</div></details></section>"""
+
+
+def main():
+    parser = argparse.ArgumentParser(description=__doc__)
+    parser.add_argument("trials", type=Path, help="directory holding A1.path, A1.csv through C3")
+    parser.add_argument("profile", choices=("matcher", "pair"), help="first trial to chart")
+    args = parser.parse_args()
+    panel = summary(args.trials)
+    baseline = (args.trials / "A1.path").read_text().strip()
+    key = "B1" if args.profile == "matcher" else "C1"
+    run = Path((args.trials / f"{key}.path").read_text().strip())
+    target = ROOT / "reports" / f"affinity-performance-{run.name}-client-5.html"
+    with tempfile.TemporaryDirectory() as tmp:
+        page = Path(tmp) / "charts.html"
+        subprocess.run([sys.executable, str(ROOT / "scripts/notebook_report.py"), str(run),
+                        "--client", "5", "--baseline", baseline, "--output", str(page)], check=True)
+        html = page.read_text().replace("</header>", "</header>\n" + panel, 1)
+        if 'id="affinity"' not in html:
+            raise ValueError("Notebook report header missing")
+        target.parent.mkdir(exist_ok=True)
+        with target.open("x") as f:
+            f.write("\n".join(line.rstrip() for line in html.splitlines()) + "\n")
+    print(target)
+
+
+if __name__ == "__main__":
+    main()
```

</details>

### `benchmarks/affinity_stats.py`

Match requests to acknowledgements, check input integrity and compute unfiltered percentiles.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/benchmarks/affinity_stats.py b/benchmarks/affinity_stats.py
new file mode 100644
index 0000000..72e0701
--- /dev/null
+++ b/benchmarks/affinity_stats.py
@@ -0,0 +1,61 @@
+"""Summarize a single RANDOM client 5 run and its concurrent scheduling probe."""
+import csv
+from pathlib import Path
+import re
+import sys
+
+
+def percentiles(values):
+    ordered = sorted(values)
+    n = len(ordered)
+    if not n:
+        raise ValueError("No samples")
+    return tuple(ordered[(q * n - 1) // 100] for q in (50, 95, 99))
+
+
+def measure(directory, probe):
+    text = (directory / "trading_engine_5.log").read_text()
+
+    if chr(0) in text or text.count(" defaultAlgoOnOrderUpdate()") != 1564:
+        raise ValueError("Interleaved or incomplete trading-engine log. Inspect before comparing.")
+
+    def stamps(log, tag):
+        return [int(t) for t in re.findall(r" TTT " + tag + r" (\d+)", log)]
+
+    sent = stamps(text, "T10_TradeEngine_LFQueue_write")
+    received = stamps(text, "T9t_TradeEngine_LFQueue_read")
+    requests = re.findall(r"Sending MEClientRequest \[type:(\w+) client:5 ticker:(\d+) oid:(\d+)", text)
+    replies = re.findall(r"Processing MEClientResponse \[type:(\w+) client:5 ticker:(\d+) coid:(\d+)", text)
+    # One acknowledgement per input in FIFO order. A single order can generate many fills.
+    acks = [(t, fields) for t, fields in zip(received, replies, strict=True) if fields[0] != "FILLED"]
+    if len(replies) != 1564 or len(requests) != 1000 or len(sent) != len(requests) or len(acks) != len(sent):
+        raise ValueError("Incomplete client 5 workload")
+    expected = {"NEW": ("ACCEPTED",), "CANCEL": ("CANCELED", "CANCEL_REJECTED")}
+    latency = []
+    for start, request, (end, reply) in zip(sent, requests, acks, strict=True):
+        if request[1:] != reply[1:] or reply[0] not in expected[request[0]]:
+            raise ValueError(f"Wrong acknowledgement for {request}: {reply}")
+        latency.append(end - start)
+
+    server = (directory / "exchange_order_server.log").read_text()
+    engine = (directory / "exchange_matching_engine.log").read_text()
+    writes = stamps(server, "T2_OrderServer_LFQueue_write")
+    reads = stamps(engine, "T3_MatchingEngine_LFQueue_read")
+    queue = [end - start for start, end in zip(writes, reads, strict=True)]
+    ticks = [int(t) for t in re.findall(r" RDTSC Exchange_MatchingEngine_processClientRequest (\d+)", engine)]
+    if len(queue) != len(sent) or len(ticks) != len(sent) or min(queue + latency) < 0:
+        raise ValueError("Incomplete measurements or invalid timestamp order")
+
+    with probe.open() as f:
+        jitter = [int(row["late_ns"]) for row in csv.DictReader(f)
+                  if sent[0] <= int(row["epoch_ns"]) <= sent[-1]]
+    return {"ack_ns": latency, "queue_ns": queue, "matcher_ticks": ticks, "wake_ns": jitter}
+
+
+if __name__ == "__main__":
+    if len(sys.argv) != 3:
+        sys.exit("Usage: python3 benchmarks/affinity_stats.py RUN_DIRECTORY PROBE.csv")
+    values = measure(Path(sys.argv[1]), Path(sys.argv[2]))
+    print("metric,count,p50,p95,p99,max")
+    for metric, samples in values.items():
+        print(metric, len(samples), *percentiles(samples), max(samples), sep=",")
```

</details>

### `common/cpu_affinity.h`

Parse optional CPU IDs and reject values outside the supported CPU set.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/common/cpu_affinity.h b/common/cpu_affinity.h
new file mode 100644
index 0000000..c7c80f1
--- /dev/null
+++ b/common/cpu_affinity.h
@@ -0,0 +1,26 @@
+#pragma once
+
+#include <charconv>
+#include <cstdlib>
+#include <sched.h>
+#include <string_view>
+
+#include "macros.h"
+
+namespace Common {
+// The workstation launcher chooses a logical CPU from its original allowed set.
+// Absence preserves the scheduler policy inherited by ordinary launches.
+inline int configuredCpu(const char *variable) {
+  const char *value = std::getenv(variable);
+  if (!value)
+    return -1;
+
+  const std::string_view text(value);
+  const auto end = value + text.size();
+  int cpu = -1;
+  const auto [next, error] = std::from_chars(value, end, cpu);
+  if (error != std::errc{} || next != end || cpu < 0 || cpu >= CPU_SETSIZE)
+    FATAL(std::string("Invalid logical CPU in ") + variable);
+  return cpu;
+}
+}  // namespace Common
```

</details>

### `exchange/matcher/matching_engine.cpp`

Use the configured CPU at matching-engine thread creation.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/exchange/matcher/matching_engine.cpp b/exchange/matcher/matching_engine.cpp
index 5925ff4..f6f9229 100644
--- a/exchange/matcher/matching_engine.cpp
+++ b/exchange/matcher/matching_engine.cpp
@@ -1,4 +1,5 @@
 #include "matching_engine.h"
+#include "common/cpu_affinity.h"

 // TODO: understand this
 namespace Exchange {
@@ -28,7 +29,8 @@ MatchingEngine::~MatchingEngine() {

 auto MatchingEngine::start() -> void {
   run_ = true;
-  ASSERT(Common::createAndStartThread(-1, "Exchange/MatchingEngine", [this]() { run(); }) != nullptr, "Failed to start MatchingEngine thread.");
+  const int cpu = Common::configuredCpu("TRADING_MATCH_CPU");
+  ASSERT(Common::createAndStartThread(cpu, "Exchange/MatchingEngine", [this]() { run(); }) != nullptr, "Failed to start MatchingEngine thread.");
 }

 auto MatchingEngine::stop() -> void {
```

</details>

### `exchange/order_server/order_server.cpp`

Optionally put the order server on another logical CPU.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/exchange/order_server/order_server.cpp b/exchange/order_server/order_server.cpp
index 7a76b24..b9e08b8 100644
--- a/exchange/order_server/order_server.cpp
+++ b/exchange/order_server/order_server.cpp
@@ -1,4 +1,5 @@
 #include "order_server.h"
+#include "common/cpu_affinity.h"

 namespace Exchange {
   OrderServer::OrderServer(ClientRequestLFQueue *client_requests, ClientResponseLFQueue *client_responses, const std::string &iface, int port)
@@ -23,7 +24,8 @@ namespace Exchange {
     run_ = true;
     tcp_server_.listen(iface_, port_);

-    ASSERT(Common::createAndStartThread(-1, "Exchange/OrderServer", [this]() { run(); }) != nullptr, "Failed to start OrderServer thread.");
+    const int cpu = Common::configuredCpu("TRADING_SERVER_CPU");
+    ASSERT(Common::createAndStartThread(cpu, "Exchange/OrderServer", [this]() { run(); }) != nullptr, "Failed to start OrderServer thread.");
   }

   auto OrderServer::stop() -> void {
```

</details>

### `scripts/keep_awake.ps1`

Hold a Windows system wake request until the parent signals completion or disconnects.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/scripts/keep_awake.ps1 b/scripts/keep_awake.ps1
new file mode 100644
index 0000000..a1e3743
--- /dev/null
+++ b/scripts/keep_awake.ps1
@@ -0,0 +1,19 @@
+$ErrorActionPreference = "Stop"
+Add-Type -Namespace Trading -Name Power -MemberDefinition @'
+    [System.Runtime.InteropServices.DllImport("kernel32.dll")]
+    public static extern uint SetThreadExecutionState(uint flags);
+'@
+# ES_CONTINUOUS + ES_SYSTEM_REQUIRED. Leave the display timer alone.
+if ([Trading.Power]::SetThreadExecutionState(2147483649) -eq 0) {
+    throw "Windows denied the system wake request"
+}
+try {
+    [Console]::WriteLine("awake")
+    # The WSL parent holds this pipe open only while the simulator runs.
+    $null = [Console]::ReadLine()
+} finally {
+    if ([Trading.Power]::SetThreadExecutionState(2147483648) -eq 0) {
+        throw "Could not release the wake request"
+    }
+    [Console]::WriteLine("released")
+}
```

</details>

### `scripts/notebook_report.py`

Support an explicit destination and the same raw comparison table as earlier experiments.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/scripts/notebook_report.py b/scripts/notebook_report.py
index 9d0da40..9736ee0 100644
--- a/scripts/notebook_report.py
+++ b/scripts/notebook_report.py
@@ -14,6 +14,8 @@ from plotly.offline import get_plotlyjs
 root = Path(__file__).resolve().parents[1]
 parser = argparse.ArgumentParser(description=__doc__)
 parser.add_argument('run', type=Path, nargs='?')
+parser.add_argument('--baseline', type=Path, help='compare raw RDTSC percentiles with another run on this host')
+parser.add_argument('--output', type=Path, help='destination for the standalone HTML')
 parser.add_argument('--client', type=int, default=5)
 args = parser.parse_args()
 run = args.run
@@ -39,17 +41,60 @@ for cell in book['cells']:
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
@@ -112,13 +157,16 @@ for source, destination in settings['HOPS']:
     pair = pair.assign(latency=pair.latency.diff())
     chart(f'{source} -> {destination}', pair[pair.tag == destination], hop=True)

-output = root / 'reports' / f'performance-{run.name}-client-{args.client}.html'
+output = args.output or root / 'reports' / f'performance-{run.name}-client-{args.client}.html'
 output.parent.mkdir(exist_ok=True)
 output.write_text(f"""<!doctype html><html lang="en"><meta charset="utf-8">
 <title>Trading performance · {escape(run.name)}</title>
 <style>
 body{{font:16px/1.55 system-ui;color:#183045;max-width:1040px;margin:40px auto;padding:0 20px}}
 header{{background:#112e46;color:white;padding:24px;border-radius:10px}}
+section table{{font:12px/1.5 monospace;border-collapse:collapse;width:100%;white-space:nowrap}}
+section th,section td{{padding:5px;border-bottom:1px solid #dae2ea;text-align:right}}
+section th:first-child{{text-align:left}}section thead{{background:#e5eff4}}section tr:hover{{background:#eef7f7}}
 summary,a{{cursor:pointer;color:#006b77}}a{{display:block}}details,h2{{margin:32px 0}}
 article{{overflow:auto;border-top:1px solid #ccdbe4;padding:16px 0;break-inside:avoid}}
 h3{{font-size:17px}}footer{{position:fixed;bottom:10px;right:12px;background:white;padding:6px}}
@@ -127,6 +175,7 @@ h3{{font-size:17px}}footer{{position:fixed;bottom:10px;right:12px;background:whi
 <header id="top">TRADING SYSTEM · {escape(run.name)} · EXCHANGE + CLIENT {args.client}
 <h1>Trading system performance</h1>
 {len(rdtsc):,} function measurements · {len(ttt):,} stage timestamps · {settings['TSC_GHZ']} GHz TSC</header>
+{comparison}
 <p>Times use the simulation clock. Each series excludes nonpositive values and observations
 at or outside its 1st and 99th percentiles. The rolling mean uses a trailing window of 1% of
 retained samples, rounded down with a minimum of one.</p>
```

</details>

### `scripts/run_affinity.py`

Resolve sibling groups, limit the simulator, pass selected pins and scope the Windows helper to the run.

<details>
<summary>Show Git diff</summary>

```diff
diff --git a/scripts/run_affinity.py b/scripts/run_affinity.py
new file mode 100644
index 0000000..4ef4b0a
--- /dev/null
+++ b/scripts/run_affinity.py
@@ -0,0 +1,92 @@
+"""Launch the local simulator with a workstation CPU budget and optional WSL sleep guard."""
+import argparse
+import contextlib
+import os
+from pathlib import Path
+import select
+import signal
+import subprocess
+import sys
+
+HERE = Path(__file__).resolve().parent
+
+
+def placement(profile):
+    allowed = os.sched_getaffinity(0)
+    if profile == "default":
+        return allowed, {}
+
+    groups = {}
+    for cpu in sorted(allowed):
+        topology = Path(f"/sys/devices/system/cpu/cpu{cpu}/topology")
+        key = tuple((topology / entry).read_text().strip()
+                    for entry in ("physical_package_id", "core_id"))
+        groups.setdefault(key, []).append(cpu)
+    cores = list(groups.values())
+    if len(cores) < 4:
+        raise ValueError("Need four available cores to leave one free. Use profile default.")
+    pins = {"TRADING_MATCH_CPU": cores[-1][0]}
+    if profile == "pair":
+        pins["TRADING_SERVER_CPU"] = cores[-2][0]
+    shared = allowed.difference(cores[0], pins.values())
+    if len(shared) < 4 or max(allowed) >= 1024:
+        raise ValueError("Need four shared CPUs and IDs below 1024. Use profile default.")
+    print(f"Outside simulator {cores[0]}, shared {sorted(shared)}, pins {pins}", flush=True)
+    return shared, pins
+
+
+@contextlib.contextmanager
+def awake(enabled):
+    if not enabled:
+        yield
+        return
+    script = (HERE / "keep_awake.ps1").read_text()
+    with subprocess.Popen(["powershell.exe", "-NoProfile", "-NonInteractive", "-Command", script],
+                          stdin=subprocess.PIPE, stdout=subprocess.PIPE, start_new_session=True) as guard:
+        try:
+            if not select.select([guard.stdout], [], [], 15)[0] or guard.stdout.readline().strip() != b"awake":
+                raise RuntimeError("Could not confirm Windows idle-sleep prevention")
+            print("Windows idle-sleep request active", flush=True)
+            yield
+        finally:
+            guard.stdin.close()
+            try:
+                guard.wait(timeout=5)
+            except subprocess.TimeoutExpired:
+                guard.kill()
+                guard.wait()
+            if guard.returncode or guard.stdout.read().strip() != b"released":
+                raise RuntimeError("Windows wake helper exited without confirming release")
+            print("Windows idle-sleep request released", flush=True)
+
+
+def main():
+    parser = argparse.ArgumentParser(description=__doc__)
+    parser.add_argument("profile", choices=("default", "matcher", "pair"))
+    parser.add_argument("--keep-awake", action="store_true", help="prevent Windows idle sleep via WSL")
+    args = parser.parse_args()
+    shared, pins = placement(args.profile)
+    env = os.environ.copy()
+    for key in ("TRADING_MATCH_CPU", "TRADING_SERVER_CPU"):
+        env.pop(key, None)
+    env.update({name: str(cpu) for name, cpu in pins.items()})
+
+    with awake(args.keep_awake):
+        os.sched_setaffinity(0, shared)
+        with subprocess.Popen(["bash", str(HERE / "run_local.sh")], env=env, start_new_session=True) as run:
+            try:
+                return run.wait()
+            except BaseException:
+                with contextlib.suppress(ProcessLookupError):
+                    os.killpg(run.pid, signal.SIGINT)
+                raise
+
+
+if __name__ == "__main__":
+    signal.signal(signal.SIGTERM, lambda *_: sys.exit(143))
+    try:
+        sys.exit(main())
+    except KeyboardInterrupt:
+        sys.exit(130)
+    except (OSError, RuntimeError, ValueError) as exc:
+        sys.exit(str(exc))
```

</details>
