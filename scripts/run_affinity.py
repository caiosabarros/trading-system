"""Launch the local simulator with a workstation CPU budget and optional WSL sleep guard."""
import argparse
import contextlib
import os
from pathlib import Path
import select
import signal
import subprocess
import sys

HERE = Path(__file__).resolve().parent


def placement(profile):
    allowed = os.sched_getaffinity(0)
    if profile == "default":
        return allowed, {}

    groups = {}
    for cpu in sorted(allowed):
        topology = Path(f"/sys/devices/system/cpu/cpu{cpu}/topology")
        key = tuple((topology / entry).read_text().strip()
                    for entry in ("physical_package_id", "core_id"))
        groups.setdefault(key, []).append(cpu)
    cores = list(groups.values())
    if len(cores) < 4:
        raise ValueError("Need four available cores to leave one free. Use profile default.")
    pins = {"TRADING_MATCH_CPU": cores[-1][0]}
    if profile == "pair":
        pins["TRADING_SERVER_CPU"] = cores[-2][0]
    shared = allowed.difference(cores[0], pins.values())
    if len(shared) < 4 or max(allowed) >= 1024:
        raise ValueError("Need four shared CPUs and IDs below 1024. Use profile default.")
    print(f"Outside simulator {cores[0]}, shared {sorted(shared)}, pins {pins}", flush=True)
    return shared, pins


@contextlib.contextmanager
def awake(enabled):
    if not enabled:
        yield
        return
    script = (HERE / "keep_awake.ps1").read_text()
    with subprocess.Popen(["powershell.exe", "-NoProfile", "-NonInteractive", "-Command", script],
                          stdin=subprocess.PIPE, stdout=subprocess.PIPE, start_new_session=True) as guard:
        try:
            if not select.select([guard.stdout], [], [], 15)[0] or guard.stdout.readline().strip() != b"awake":
                raise RuntimeError("Could not confirm Windows idle-sleep prevention")
            print("Windows idle-sleep request active", flush=True)
            yield
        finally:
            guard.stdin.close()
            try:
                guard.wait(timeout=5)
            except subprocess.TimeoutExpired:
                guard.kill()
                guard.wait()
            if guard.returncode or guard.stdout.read().strip() != b"released":
                raise RuntimeError("Windows wake helper exited without confirming release")
            print("Windows idle-sleep request released", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("profile", choices=("default", "matcher", "pair"))
    parser.add_argument("--keep-awake", action="store_true", help="prevent Windows idle sleep via WSL")
    args = parser.parse_args()
    shared, pins = placement(args.profile)
    env = os.environ.copy()
    for key in ("TRADING_MATCH_CPU", "TRADING_SERVER_CPU"):
        env.pop(key, None)
    env.update({name: str(cpu) for name, cpu in pins.items()})

    with awake(args.keep_awake):
        os.sched_setaffinity(0, shared)
        with subprocess.Popen(["bash", str(HERE / "run_local.sh")], env=env, start_new_session=True) as run:
            try:
                return run.wait()
            except BaseException:
                with contextlib.suppress(ProcessLookupError):
                    os.killpg(run.pid, signal.SIGINT)
                raise


if __name__ == "__main__":
    signal.signal(signal.SIGTERM, lambda *_: sys.exit(143))
    try:
        sys.exit(main())
    except KeyboardInterrupt:
        sys.exit(130)
    except (OSError, RuntimeError, ValueError) as exc:
        sys.exit(str(exc))
