#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
bin="$PWD/cmake-build-release"
cmake -S . -B "$bin" -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build "$bin" -j4
mkdir -p logs
cd "$(mktemp -d "$PWD/logs/run-XXXXXXXX")"
echo "Logs in $PWD"
"$bin/exchange_main" >exchange.console.log 2>&1 &
exchange=$!
stop_exchange() {
  kill -INT "$exchange" 2>/dev/null || true
  wait "$exchange"
}
trap stop_exchange EXIT
trap 'exit 130' INT TERM
for i in {1..30}; do
  kill -0 "$exchange" || { cat exchange.console.log; exit 1; }
  grep -q 'Exchange/OrderServer' exchange.console.log && break
  sleep 1
done
grep -q 'Exchange/OrderServer' exchange.console.log || { cat exchange.console.log; exit 1; }
echo "Starting RANDOM client 5"
"$bin/trading_main" 5 RANDOM 2>&1 | tee client.console.log
echo "Stopping exchange"
trap - EXIT
stop_exchange
for file in exchange_{main,matching_engine,order_server,market_data_publisher,snapshot_synthesizer}.log trading_{main,engine,order_gateway,market_data_consumer}_5.log; do
  test -s "$file" || { echo "Missing or empty $file"; exit 1; }
done
echo "Finished. Logs in $PWD"
