#!/usr/bin/env bash

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
MONITOR="${1:-$ROOT/build/can-monitor}"

echo "[SMOKE] Starting CAN monitor validation..."

OUTPUT="$("$MONITOR" < "$ROOT/tests/demo.txt")"

echo "$OUTPUT"

grep -qw "TIMEOUT" <<< "$OUTPUT"
grep -qw "RECOVERED" <<< "$OUTPUT"

echo "[PASS] CAN monitor smoke test"
