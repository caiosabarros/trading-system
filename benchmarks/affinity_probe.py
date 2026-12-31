"""Measure wake-up delay on one CPU while running the supplied command unchanged."""
import os
import subprocess
import sys
import time

if len(sys.argv) < 3:
    sys.exit("Usage: python3 benchmarks/affinity_probe.py CPU COMMAND [ARGS...]")
cpu = int(sys.argv[1])
if cpu not in os.sched_getaffinity(0):
    sys.exit("Probe CPU is outside the allowed set")

# Start the command before narrowing this observer's own affinity.
samples = []
with subprocess.Popen(sys.argv[2:], stdout=sys.stderr) as child:
    os.sched_setaffinity(0, {cpu})
    period = 10_000_000
    deadline = time.monotonic_ns()
    while child.poll() is None:
        deadline += period
        time.sleep(max(0, deadline - time.monotonic_ns()) / 1e9)
        late = time.monotonic_ns() - deadline
        samples.append((time.time_ns(), late))
        # Skip missed periods instead of manufacturing a burst of catch-up samples.
        deadline += max(0, late // period) * period

print("epoch_ns,late_ns")
for timestamp, late in samples:
    print(timestamp, late, sep=",")
sys.exit(child.returncode)
