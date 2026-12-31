"""Build an offline HTML performance report for one local simulation."""
import argparse
import hashlib
import re
from collections import defaultdict
from datetime import datetime, timezone
from html import escape
from math import ceil
from pathlib import Path

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("run", nargs="?", type=Path, help="log directory (default: latest run)")
run = parser.parse_args().run or max((root / "logs").glob("run-*/exchange.console.log"),
                                     key=lambda f: f.stat().st_mtime, default=None)
if not run:
    parser.error("Run bash scripts/run_local.sh first.")
if run.is_file():
    run = run.parent

ticks, events = defaultdict(list), defaultdict(list)
manifest = []
requests = trades = responses = 0
for path in sorted(run.glob("*.log")):
    data = path.read_bytes()
    manifest.append(f"{hashlib.sha256(data).hexdigest()}  {escape(path.name)}")
    if path.name == "exchange_matching_engine.log":
        requests = data.count(b"Processing MEClientRequest")
        responses = data.count(b"Sending MEClientResponse")
    if path.name == "exchange_market_data_publisher.log":
        trades = data.count(b"type:TRADE")
    for tag_type, tag, value in re.findall(
            rb"(?m)^\S+ (RDTSC|TTT) (\w+) (\d+)\r?$", data):
        series = ticks if tag_type == b"RDTSC" else events
        series[tag.decode()].append(int(value))

if not ticks or not events:
    parser.error(f"{run} needs both RDTSC and TTT records. Rebuild and run the simulator first.")

start = min(map(min, events.values()))
end = max(map(max, events.values()))
date = datetime.fromtimestamp(start // 10**9, timezone.utc)
rows = []
for name, values in ticks.items():
    values.sort()
    rows.append((name, len(values), *(values[ceil(q * len(values) / 100) - 1]
                                     for q in (50, 95, 99))))
rows.sort(key=lambda row: -row[-1])
peak = max(1, rows[0][-1])
stats = ""
for name, count, median, p95, p99 in rows:
    stats += f"""<tr><th>{name}</th><td>{count:,}</td><td>{median:,}</td>
    <td>{p95:,}</td><td>{p99:,}</td><td><meter min="0" max="{peak}"
    value="{p99}" title="{p99:,} ticks"></meter></td></tr>"""

width = max(10**9, ceil((end - start + 1) / 60))
bins = (end - start) // width + 1
timeline = ""
for name in sorted(events, key=lambda s: (int(re.search(r'\d+', s)[0]) if re.search(r'\d+', s) else 0, s)):
    counts = [0] * bins
    for t in events[name]:
        counts[(t - start) // width] += 1
    high = max(counts)
    bars = "".join(f'<i title="+{i*width/1e9:.2f}s · {n:,} events" '
                   f'style="height:{100*n/high}%"></i>' for i, n in enumerate(counts))
    timeline += f'<tr><th>{name}</th><td>{len(events[name]):,}</td><td><div>{bars}</div></td></tr>'

report = f"""<!doctype html><html lang="en"><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Trading simulator · {escape(run.name)}</title>
<style>
body{{max-width:1100px;margin:4% auto;padding:0 3%;font:16px/1.5 system-ui;color:#163048}}
header{{background:#102d43;color:white;padding:28px;border-radius:12px}}
h1,h2{{line-height:1.2}} h2{{margin-top:2em}} small{{color:#70e0cd;letter-spacing:2px}}
section,pre{{overflow:auto}}table{{width:100%;border-collapse:collapse;font:14px/1.6 monospace}}
td,th{{text-align:right;padding:6px;border-bottom:1px solid #d9e4e8}}
th:first-child{{text-align:left}}tr:hover{{background:#eef8f9}}
meter{{width:100%;accent-color:teal}}td:last-child{{width:32%}}
div{{display:flex;align-items:end;height:30px;gap:2px;min-width:220px}}
i{{flex:1;background:#087e83}}i:hover{{background:#ed9134}}
summary{{cursor:pointer;font-weight:bold}}details{{margin:2em 0}}
@media print{{body{{margin:0}}tr{{break-inside:avoid}}*{{print-color-adjust:exact}}}}
</style>
<header><small>TRADING SYSTEM / LOCAL SIMULATION</small><h1>Trading system performance</h1>
{escape(run.name)} · {date:%Y-%m-%d %H:%M:%S} UTC · {(end-start)/1e9:.2f} s of recorded activity
<h2>{requests:,} requests · {responses:,} responses · {trades:,} trades</h2>
Counts from the exchange matching engine and market data publisher.</header>
<h2>Operation duration · RDTSC</h2>
<p>Nearest-rank percentiles of elapsed timestamp-counter ticks. No CPU frequency assumption.
Bars compare the 99th percentile across operations. Logging and scheduling can affect these measurements.</p>
<section><table><tr><th>Operation</th><th>Samples</th><th>P50</th><th>P95</th><th>P99</th><th>P99 ticks</th></tr>
{stats}</table></section>
<h2>Pipeline activity · TTT</h2>
<p>Each bar counts events in a {width/1e9:g} s interval from the first timestamp.
Each row scales to its own peak. Hover for counts. The logs lack correlation IDs,
so these timestamps cannot establish per-order latency across stages.</p>
<section><table><tr><th>Stage</th><th>Events</th><th>Elapsed time →</th></tr>
{timeline}</table></section>
<details><summary>Source logs and SHA-256 checksums</summary><pre>{chr(10).join(manifest)}</pre></details>
</html>"""
output = run / "performance.html"
output.write_text(report, encoding="utf-8")
print(output.resolve())
