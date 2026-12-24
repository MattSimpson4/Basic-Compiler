#!/usr/bin/env bash
set -euo pipefail

BIN="${1:?usage: run_tests.sh /path/to/calc_ast}"
TEST_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

failures=0
for expr_file in "$TEST_DIR"/*.expr; do
    [ -e "$expr_file" ] || continue
    base="${expr_file%.expr}"
    expected_file="${base}.out"
    actual_file="$(mktemp)"

    set +e
    "$BIN" < "$expr_file" > "$actual_file" 2>&1
    rc=$?
    set -e

    if [ ! -f "$expected_file" ]; then
        echo "MISSING expected file: $expected_file"
        failures=$((failures + 1))
        rm -f "$actual_file"
        continue
    fi

    if ! diff -u "$expected_file" "$actual_file"; then
        echo "FAIL: $(basename "$expr_file") (exit $rc)"
        failures=$((failures + 1))
    else
        echo "PASS: $(basename "$expr_file")"
    fi
    rm -f "$actual_file"
done

exit "$failures"