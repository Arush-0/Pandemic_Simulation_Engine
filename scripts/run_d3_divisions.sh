#!/bin/bash

set -e

GRID=1000
DAYS=200
THREADS=14
CHUNKS=112
REPEATS=5
OUTPUT="results/d3_divisions.csv"

DIVISIONS=(rows blocks interleaved)

mkdir -p results

echo "threads,chunks,division,repeat,time_seconds" > "$OUTPUT"

for DIV in "${DIVISIONS[@]}"; do
    echo "Testing division: $DIV"

    for R in $(seq 1 "$REPEATS"); do
        TIME=$(./build/performance_benchmark \
            "$GRID" "$DAYS" "$THREADS" "$CHUNKS" thread-pool "$DIV")

        echo "$THREADS,$CHUNKS,$DIV,$R,$TIME" >> "$OUTPUT"
        echo "  Repetition $R: $TIME seconds"
    done
done

echo
echo "D3.2 experiment completed."
echo "Results saved to $OUTPUT"
