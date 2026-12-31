"""Render the performance notebook's charts offline without a notebook server."""
import argparse
import ast
import json
import platform
from html import escape
from pathlib import Path

import pandas as pd
import plotly
import plotly.graph_objects as go
from plotly.offline import get_plotlyjs

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('run', type=Path, nargs='?')
parser.add_argument('--client', type=int, default=5)
args = parser.parse_args()
run = args.run
if run is None:
    latest = max((root / 'logs').glob('run-*/exchange.console.log'),
                 key=lambda p: p.stat().st_mtime, default=None)
    if not latest:
        parser.error('No local run found')
    run = latest.parent

# Read configuration without executing arbitrary notebook cells.
book = json.loads((root / 'notebooks/perf_analysis.ipynb').read_text())
settings = {}
for cell in book['cells']:
    if cell['cell_type'] != 'code':
        continue
    source = ''.join(cell['source'])
    if 'TSC_GHZ =' not in source and 'HOPS =' not in source:
        continue
    for node in ast.parse(source).body:
        if isinstance(node, ast.Assign) and isinstance(node.targets[0], ast.Name):
            key = node.targets[0].id
            if key in ('TSC_GHZ', 'HOPS'):
                settings[key] = ast.literal_eval(node.value)

records = {'RDTSC': [], 'TTT': []}
for pattern in ('exchange*.log', f'*_{args.client}.log'):
    paths = sorted(run.glob(pattern))
    if not paths:
        parser.error(f'No {pattern} in {run}')
    for path in paths:
        with path.open(errors='replace') as log:
            for line in log:
                parts = line.split()
                if len(parts) == 4 and parts[1] in records and parts[3].isdigit():
                    records[parts[1]].append((parts[0], parts[2], int(parts[3])))


def frame(kind):
    df = pd.DataFrame(records[kind], columns=['timestamp', 'tag', 'latency'])
    df = df[df.timestamp.str.fullmatch(r'\d{2}:\d{2}:\d{2}\.\d{9}')]
    df = df.assign(timestamp="1900-01-01T" + df.timestamp)
    df = df.dropna().drop_duplicates().sort_values('timestamp')
    if df.empty:
        parser.error(f'No valid {kind} records')
    return df


rdtsc, ttt = frame('RDTSC'), frame('TTT')
rdtsc = rdtsc.assign(latency=rdtsc.latency / settings["TSC_GHZ"])
charts = []
index = []


def chart(name, data, hop=False):
    data = data[data.latency > 0]
    low, high = data.latency.quantile([.01, .99])
    data = data[(data.latency > low) & (data.latency < high)]
    number = len(index) + 1
    label = escape(name)
    index.append(f'<a href="#g{number}">{number:02} · {label}</a>')
    charts.append(f'<article id="g{number}"><h3>{number:02} · {label}</h3>')
    if data.empty:
        charts.append('<p>No observations after filtering.</p></article>')
        return
    mean = data.latency.mean()
    window = max(1, len(data) // 100)
    scale, unit = 1, 'nanoseconds'
    if hop and mean >= 1_000_000:
        scale, unit = 1_000_000, 'milliseconds'
    elif mean >= 1000:
        scale, unit = 1000, 'microseconds'
    y = data.latency / scale
    fig = go.Figure()
    for values, suffix in [(y, ''), (y.rolling(window).mean(), ' mean')]:
        fig.add_trace(go.Scatter(x=data.timestamp, y=values, name=name + suffix))
    fig.update_layout(title=f'performance {name} {unit}', height=750, width=1000,
                      hovermode='x', legend=dict(yanchor='top', y=.99, xanchor='left', x=.01),
                      xaxis_tickformat='%H:%M:%S.%L', title_font_size=16)
    charts.append(f'<p>{len(data):,} observations · Mean {mean/scale:,.4f} {unit} · Rolling window {window}</p>')
    charts.append(fig.to_html(full_html=False, include_plotlyjs=False,
                              config={'displaylogo': False}, div_id=f'plot{number}'))
    charts.append('</article>')


charts.append('<h2>01 / Internal function latency · RDTSC</h2>')
for tag, data in rdtsc.groupby('tag', sort=False):
    chart(tag, data)
charts.append("""<h2>02 / Hop timing estimates · TTT</h2>
<p>Each chart merges two stages by logged time and keeps positive differences ending at
the destination, as in the notebook. Consecutive destination events can contribute.
Without message IDs these estimates cannot establish per-order transit times.</p>""")
for source, destination in settings['HOPS']:
    pair = ttt[ttt.tag.isin([source, destination])].copy()
    # Difference integer nanosecond timestamps before scaling to avoid float rounding.
    pair = pair.assign(latency=pair.latency.diff())
    chart(f'{source} -> {destination}', pair[pair.tag == destination], hop=True)

output = root / 'reports' / f'performance-{run.name}-client-{args.client}.html'
output.parent.mkdir(exist_ok=True)
output.write_text(f"""<!doctype html><html lang="en"><meta charset="utf-8">
<title>Trading performance · {escape(run.name)}</title>
<style>
body{{font:16px/1.55 system-ui;color:#183045;max-width:1040px;margin:40px auto;padding:0 20px}}
header{{background:#112e46;color:white;padding:24px;border-radius:10px}}
summary,a{{cursor:pointer;color:#006b77}}a{{display:block}}details,h2{{margin:32px 0}}
article{{overflow:auto;border-top:1px solid #ccdbe4;padding:16px 0;break-inside:avoid}}
h3{{font-size:17px}}footer{{position:fixed;bottom:10px;right:12px;background:white;padding:6px}}
@media print{{footer{{display:none}}}}
</style><script>{get_plotlyjs()}</script>
<header id="top">TRADING SYSTEM · {escape(run.name)} · EXCHANGE + CLIENT {args.client}
<h1>Trading system performance</h1>
{len(rdtsc):,} function measurements · {len(ttt):,} stage timestamps · {settings['TSC_GHZ']} GHz TSC</header>
<p>Times use the simulation clock. Each series excludes nonpositive values and observations
at or outside its 1st and 99th percentiles. The rolling mean uses a trailing window of 1% of
retained samples, rounded down with a minimum of one.</p>
<details><summary>Jump to a chart ({len(index)})</summary>{''.join(index)}</details>
{''.join(charts)}
<h2>Session information</h2>Python {platform.python_version()} · pandas {pd.__version__} · Plotly {plotly.__version__}
<footer><a href="#top">↑ Chart index</a></footer></html>""", encoding='utf-8')
print(output)
