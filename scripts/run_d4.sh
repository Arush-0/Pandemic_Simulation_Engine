#!/bin/bash
set -e

GRID=1000
DAYS=200
REPEATS=5

BETAS="0.05,0.08,0.12,0.15"
VACCINATIONS="0.0,0.2"
SEEDS="42,43,44,45"

mkdir -p results

OUTPUT="results/d4_parallelism.csv"
echo "runs_at_once,threads_per_run,repeat,total_seconds,runs_per_second" > "$OUTPUT"

while read -r RUNS THREADS; do
    echo "Configuration: $RUNS runs at once, $THREADS threads per run"

    for REP in $(seq 1 "$REPEATS"); do
        CSV="results/d4_config_${RUNS}x${THREADS}_rep${REP}.csv"

        START=$(date +%s.%N)

        ./build/pandemic_sim \
            --grid "$GRID" \
            --days "$DAYS" \
            --sweep \
            --sweep-betas "$BETAS" \
            --sweep-vaccinations "$VACCINATIONS" \
            --sweep-seeds "$SEEDS" \
            --sweep-concurrency "$RUNS" \
            --threads "$THREADS" \
            --sweep-output "$CSV"

        END=$(date +%s.%N)
        ELAPSED=$(awk -v s="$START" -v e="$END" 'BEGIN {printf "%.6f", e-s}')
        THROUGHPUT=$(awk -v t="$ELAPSED" 'BEGIN {printf "%.6f", 32/t}')

        echo "$RUNS,$THREADS,$REP,$ELAPSED,$THROUGHPUT" >> "$OUTPUT"
        echo "  Repetition $REP: ${ELAPSED}s, ${THROUGHPUT} runs/s"
    done
done <<EOF
1 14
2 7
7 2
14 1
EOF

echo "D4 experiment completed: $OUTPUT"
