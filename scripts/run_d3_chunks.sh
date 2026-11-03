#!/bin/bash

set -e

GRID=1000
DAYS=200
THREADS=14
REPEATS=5
OUTPUT="results/d3_chunk_sizes.csv"

CHUNK_COUNTS=(14 28 56 112 224 448 896)

mkdir -p results

echo "threads,chunks,repeat,time_seconds" > "$OUTPUT"

for C in "${CHUNK_COUNTS[@]}"; do
    echo "Testing $THREADS workers with $C chunks..."

    for R in $(seq 1 "$REPEATS"); do
        TIME=$(./build/performance_benchmark \
            "$GRID" "$DAYS" "$THREADS" "$C" thread-pool rows)

        echo "$THREADS,$C,$R,$TIME" >> "$OUTPUT"
        echo "  Repetition $R: $TIME seconds"
    done
done

echo "D3.1 experiment completed."
echo "Results saved to $OUTPUT"
