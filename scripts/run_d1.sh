#!/bin/bash

set -e

GRID=4000
DAYS=200
CHUNKS=56
REPEATS=5
OUTPUT="results/d1_strong_scaling.csv"

THREAD_COUNTS=(1 2 4 8 14 28)

mkdir -p results

echo "threads,repeat,time_seconds" > "$OUTPUT"

for T in "${THREAD_COUNTS[@]}"; do
    echo "Running D1 with $T threads..."

    for R in $(seq 1 "$REPEATS"); do
        TIME=$(./build/performance_benchmark \
            "$GRID" "$DAYS" "$T" "$CHUNKS" thread-pool)

        echo "$T,$R,$TIME" >> "$OUTPUT"
        echo "  Repetition $R: $TIME seconds"
    done
done

echo
echo "D1 experiment completed."
echo "Raw results saved to $OUTPUT"
