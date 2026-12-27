#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$ROOT_DIR/build/ci"

echo "=== Configuring project ==="

cmake -S "$ROOT_DIR" -B "$BUILD_DIR" \
    -G "Unix Makefiles" \
    -DCMAKE_BUILD_TYPE=Debug

echo "=== Building project ==="

cmake --build "$BUILD_DIR" --parallel 2

echo "=== Running tests ==="

ctest --test-dir "$BUILD_DIR" \
    --output-on-failure \
    --output-junit "$BUILD_DIR/results.xml"

echo "=== Running smoke test ==="

bash "$ROOT_DIR/smoke.sh" "$BUILD_DIR/can-monitor"

echo "=== CI pipeline passed ==="


