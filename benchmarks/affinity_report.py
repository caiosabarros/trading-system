"""Add the workstation comparison to the first pinned run's offline notebook report."""
import argparse
from html import escape
from pathlib import Path
from statistics import median
import subprocess
import sys
import tempfile

from affinity_stats import measure, percentiles

ROOT = Path(__file__).resolve().parents[1]
PROFILES = {"A": "Default", "B": "Matcher", "C": "Pair"}
METRICS = (("ack_ns", "Acknowledgement"), ("wake_ns", "Wake delay"), ("queue_ns", "Matcher queue"))


def summary(trials):
    rows = []
    for label, profile in PROFILES.items():
        for i in range(1, 4):
            key = f"{label}{i}"
            run = Path((trials / f"{key}.path").read_text().strip())
            values = measure(run, trials / f"{key}.csv")
            row = [percentiles(values[tag])[2] / 1e6 for tag, _ in METRICS]
            rows.append((label, profile, run, row))
    if len({run.resolve() for _, _, run, _ in rows}) != len(rows):
        raise ValueError("Expected nine distinct run directories")

    cards = []
    for column, (_, title) in enumerate(METRICS):
        bars = []
        scores = {key: median(row[column] for label, _, _, row in rows if label == key)
                  for key in PROFILES}
        scale = max(scores.values()) or 1
        for key, value in scores.items():
            width = 100 * value / scale
            bars.append(f'<div>{PROFILES[key]} <b style="float:right">{value:.3f} ms</b></div>'
                        f'<div style="background:#e3ecee;margin:3px 0 12px">'
                        f'<div style="background:#007778;width:{width:.3f}%;height:9px"></div></div>')
        cards.append(f'<div style="flex:1;min-width:200px"><h3>{title}</h3>{"".join(bars)}</div>')

    body = "".join(f'<tr><th>{profile}</th><td>{escape(run.name)}</td>' +
                   "".join(f'<td>{value:.3f}</td>' for value in row) + '</tr>'
                   for _, profile, run, row in rows)
    headings = "".join(f"<th>{title} (ms)</th>" for _, title in METRICS)
    return f"""<section id="affinity">
<h2>CPU affinity · median P99 across three trials</h2>
<p>Default lets Linux schedule all workers. Matcher leaves the first core available
and pins the matching engine. Pair also pins the order server on a different core.
Shorter bars are better. Each panel has its own scale starting at zero.</p>
<div style="display:flex;flex-wrap:wrap;gap:28px">{''.join(cards)}</div>
<p>Acknowledgement spans the client request and its non-fill response (T10 to T9t).
Wake delay measures how late a separate 10 ms timer ran during submissions.
Matcher queue spans T2 to T3. Each request metric includes 1,000 observations per run.</p>
<details><summary>All nine P99 results</summary><div style="overflow:auto">
<table><thead><tr><th>Profile</th><th>Run</th>{headings}</tr></thead><tbody>{body}</tbody></table>
</div></details></section>"""


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("trials", type=Path, help="directory holding A1.path, A1.csv through C3")
    parser.add_argument("profile", choices=("matcher", "pair"), help="first trial to chart")
    args = parser.parse_args()
    panel = summary(args.trials)
    baseline = (args.trials / "A1.path").read_text().strip()
    key = "B1" if args.profile == "matcher" else "C1"
    run = Path((args.trials / f"{key}.path").read_text().strip())
    target = ROOT / "reports" / f"affinity-performance-{run.name}-client-5.html"
    with tempfile.TemporaryDirectory() as tmp:
        page = Path(tmp) / "charts.html"
        subprocess.run([sys.executable, str(ROOT / "scripts/notebook_report.py"), str(run),
                        "--client", "5", "--baseline", baseline, "--output", str(page)], check=True)
        html = page.read_text().replace("</header>", "</header>\n" + panel, 1)
        if 'id="affinity"' not in html:
            raise ValueError("Notebook report header missing")
        target.parent.mkdir(exist_ok=True)
        with target.open("x") as f:
            f.write("\n".join(line.rstrip() for line in html.splitlines()) + "\n")
    print(target)


if __name__ == "__main__":
    main()
