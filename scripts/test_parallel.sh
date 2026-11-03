#!/bin/bash

set -e

GRID=100
DAYS=30
SEED=42
THREAD_COUNTS=(1 2 3 4 7 8 16)
DIVISIONS=(rows blocks interleaved)
EXECUTIONS=(thread-per-day thread-pool)

mkdir -p results

echo "Building project..."
cmake --build build -j2

echo "Generating sequential baseline..."
./build/pandemic_sim \
    --grid "$GRID" \
    --days "$DAYS" \
    --seed "$SEED" \
    --threads 1 \
    --output results/sequential_check.csv

for execution in "${EXECUTIONS[@]}"; do
    for division in "${DIVISIONS[@]}"; do
        for threads in "${THREAD_COUNTS[@]}"; do

            output="results/${execution}_${division}_T${threads}.csv"

            echo "Testing: execution=$execution division=$division T=$threads"

            ./build/pandemic_sim \
                --grid "$GRID" \
                --days "$DAYS" \
                --seed "$SEED" \
                --threads "$threads" \
                --chunks 16 \
                --execution "$execution" \
                --division "$division" \
                --output "$output" > /dev/null

            if diff -q results/sequential_check.csv "$output" > /dev/null; then
                echo "PASS"
            else
                echo "FAIL: $output differs from sequential baseline"
                exit 1
            fi

        done
    done
done

echo "All Part B correctness checks passed."
