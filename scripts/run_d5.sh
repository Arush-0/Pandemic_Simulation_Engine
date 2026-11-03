#!/bin/bash
set -euo pipefail

GRID=1000
DAYS=200
THREADS=14
CHUNKS=112
REPEATS=5

mkdir -p results snapshots
CSV="results/d5_results.csv"

if [[ ! -f "$CSV" ]]; then
    echo "mode,latency_ms,interval,queue,repeat,seconds,max_rss_kb" > "$CSV"
fi

run_case() {
    local mode="$1"
    local latency="$2"
    local interval="$3"
    local queue="$4"
    local repeat="$5"

    # Skip a measurement if it is already present in the CSV.
    if awk -F, -v m="$mode" -v l="$latency" -v k="$interval" \
        -v q="$queue" -v r="$repeat" \
        'NR > 1 && $1 == m && $2 == l && $3 == k && $4 == q && $5 == r { found=1 } END { exit !found }' "$CSV"; then
        echo "Already recorded: mode=$mode latency=$latency K=$interval Q=$queue repeat=$repeat"
        return
    fi

    local args=(
        --grid "$GRID"
        --days "$DAYS"
        --threads "$THREADS"
        --chunks "$CHUNKS"
        --division rows
        --execution thread-pool
        --output results/d5_simulation.csv
        --io-latency "$latency"
    )

    if [[ "$mode" != "none" ]]; then
        args+=(--snapshot-interval "$interval")
    fi

    if [[ "$mode" == "async" ]]; then
        args+=(--async-snapshots --max-pending-snapshots "$queue")
    fi

    rm -f results/snapshot_day_*.ppm

    local timing
    timing=$(/usr/bin/time -f '%e,%M' -o /tmp/d5_time.txt \
        ./build/pandemic_sim "${args[@]}" >/dev/null)

    echo "$mode,$latency,$interval,$queue,$repeat,$(cut -d, -f1 /tmp/d5_time.txt),$(cut -d, -f2 /tmp/d5_time.txt)" >> "$CSV"
    echo "Completed: mode=$mode latency=$latency K=$interval Q=$queue repeat=$repeat"
}

# Baseline: no snapshots. I/O latency is irrelevant in this mode.
for repeat in $(seq 1 "$REPEATS"); do
    run_case none 0 0 0 "$repeat"
done

# Blocking and asynchronous snapshots for each latency and interval.
for latency in 0 100 250; do
    for interval in 10 20; do
        for repeat in $(seq 1 "$REPEATS"); do
            run_case blocking "$latency" "$interval" 0 "$repeat"
        done

        for queue in 1 2 4; do
            for repeat in $(seq 1 "$REPEATS"); do
                run_case async "$latency" "$interval" "$queue" "$repeat"
            done
        done
    done
done

echo
echo "D5 experiments completed. Raw results: $CSV"
