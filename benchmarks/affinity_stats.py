"""Summarize a single RANDOM client 5 run and its concurrent scheduling probe."""
import csv
from pathlib import Path
import re
import sys


def percentiles(values):
    ordered = sorted(values)
    n = len(ordered)
    if not n:
        raise ValueError("No samples")
    return tuple(ordered[(q * n - 1) // 100] for q in (50, 95, 99))


def measure(directory, probe):
    text = (directory / "trading_engine_5.log").read_text()

    if chr(0) in text or text.count(" defaultAlgoOnOrderUpdate()") != 1564:
        raise ValueError("Interleaved or incomplete trading-engine log. Inspect before comparing.")

    def stamps(log, tag):
        return [int(t) for t in re.findall(r" TTT " + tag + r" (\d+)", log)]

    sent = stamps(text, "T10_TradeEngine_LFQueue_write")
    received = stamps(text, "T9t_TradeEngine_LFQueue_read")
    requests = re.findall(r"Sending MEClientRequest \[type:(\w+) client:5 ticker:(\d+) oid:(\d+)", text)
    replies = re.findall(r"Processing MEClientResponse \[type:(\w+) client:5 ticker:(\d+) coid:(\d+)", text)
    # One acknowledgement per input in FIFO order. A single order can generate many fills.
    acks = [(t, fields) for t, fields in zip(received, replies, strict=True) if fields[0] != "FILLED"]
    if len(replies) != 1564 or len(requests) != 1000 or len(sent) != len(requests) or len(acks) != len(sent):
        raise ValueError("Incomplete client 5 workload")
    expected = {"NEW": ("ACCEPTED",), "CANCEL": ("CANCELED", "CANCEL_REJECTED")}
    latency = []
    for start, request, (end, reply) in zip(sent, requests, acks, strict=True):
        if request[1:] != reply[1:] or reply[0] not in expected[request[0]]:
            raise ValueError(f"Wrong acknowledgement for {request}: {reply}")
        latency.append(end - start)

    server = (directory / "exchange_order_server.log").read_text()
    engine = (directory / "exchange_matching_engine.log").read_text()
    writes = stamps(server, "T2_OrderServer_LFQueue_write")
    reads = stamps(engine, "T3_MatchingEngine_LFQueue_read")
    queue = [end - start for start, end in zip(writes, reads, strict=True)]
    ticks = [int(t) for t in re.findall(r" RDTSC Exchange_MatchingEngine_processClientRequest (\d+)", engine)]
    if len(queue) != len(sent) or len(ticks) != len(sent) or min(queue + latency) < 0:
        raise ValueError("Incomplete measurements or invalid timestamp order")

    with probe.open() as f:
        jitter = [int(row["late_ns"]) for row in csv.DictReader(f)
                  if sent[0] <= int(row["epoch_ns"]) <= sent[-1]]
    return {"ack_ns": latency, "queue_ns": queue, "matcher_ticks": ticks, "wake_ns": jitter}


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("Usage: python3 benchmarks/affinity_stats.py RUN_DIRECTORY PROBE.csv")
    values = measure(Path(sys.argv[1]), Path(sys.argv[2]))
    print("metric,count,p50,p95,p99,max")
    for metric, samples in values.items():
        print(metric, len(samples), *percentiles(samples), max(samples), sep=",")
