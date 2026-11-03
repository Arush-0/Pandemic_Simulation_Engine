#!/bin/bash

set -e

DAYS=200
CHUNKS=56
REPEATS=5
OUTPUT="results/d2_weak_scaling.csv"

THREAD_COUNTS=(1 2 4 8 14)
GRID_SIZES=(1000 1414 2000 2828 3742)

mkdir -p results

echo "threads,grid_size,repeat,total_cells,cells_per_thread,time_seconds" > "$OUTPUT"

for i in "${!THREAD_COUNTS[@]}"; do
    T=${THREAD_COUNTS[$i]}
    GRID=${GRID_SIZES[$i]}
    TOTAL_CELLS=$((GRID * GRID))
    CELLS_PER_THREAD=$((TOTAL_CELLS / T))

    echo "Running D2: $T threads, grid ${GRID}x${GRID}..."

    for R in $(seq 1 "$REPEATS"); do
        TIME=$(./build/performance_benchmark \
            "$GRID" "$DAYS" "$T" "$CHUNKS" thread-pool)

        echo "$T,$GRID,$R,$TOTAL_CELLS,$CELLS_PER_THREAD,$TIME" >> "$OUTPUT"
        echo "  Repetition $R: $TIME seconds"
    done
done

echo
echo "D2 experiment completed."
echo "Raw results saved to $OUTPUT"
