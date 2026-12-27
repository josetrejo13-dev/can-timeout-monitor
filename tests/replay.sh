#!/usr/bin/env bash

set -euo pipefail

TEST_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [[ $# -ne 1 ]]; then
    echo "Usage: $0 <executable>" >&2
    exit 2
fi

ACTUAL="$(mktemp)"

trap 'rm -f "$ACTUAL"' EXIT

"$1" < "$TEST_DIR/demo.txt" > "$ACTUAL"

diff -u "$TEST_DIR/expected.txt" "$ACTUAL"

echo "[PASS] CAN replay integration test"
