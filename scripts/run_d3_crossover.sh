#!/bin/bash
set -e

DAYS=200
THREADS=14
CHUNKS=14
REPEATS=5
GRID_SIZES=(50 100 200 300 500 750 1000)

OUTPUT="results/d3_crossover.csv"
mkdir -p results

echo "grid_size,mode,repeat,time_seconds" > "$OUTPUT"

for GRID in "${GRID_SIZES[@]}"; do
    for MODE in sequential thread-per-day thread-pool; do

        if [ "$MODE" = "sequential" ]; then
            T=1
            C=1
        else
            T=$THREADS
            C=$CHUNKS
        fi

        echo "Grid=$GRID Mode=$MODE"

        for R in $(seq 1 "$REPEATS"); do
            TIME=$(./build/performance_benchmark \
                "$GRID" "$DAYS" "$T" "$C" "$MODE" rows)

            echo "$GRID,$MODE,$R,$TIME" >> "$OUTPUT"
            echo "  Repetition $R: $TIME seconds"
        done
    done
done

echo "D3.3 experiment completed: $OUTPUT"
