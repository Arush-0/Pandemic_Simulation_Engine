import csv
from collections import defaultdict
from statistics import median
import matplotlib.pyplot as plt

INPUT = "results/d5_results_clean.csv"

groups = defaultdict(list)

with open(INPUT, newline="") as f:
    for row in csv.DictReader(f):
        key = (
            row["mode"],
            int(row["latency_ms"]),
            int(row["interval"]),
            int(row["queue"])
        )
        groups[key].append({
            "time": float(row["seconds"]),
            "memory": int(row["max_rss_kb"])
        })

def med(key, field):
    return median(x[field] for x in groups[key])

# Graph 1: Blocking vs asynchronous execution time, K=10.
latencies = [0, 100, 250]
plt.figure(figsize=(9, 5))

baseline = med(("none", 0, 0, 0), "time")
plt.axhline(baseline, linestyle="--", label="No snapshots")

plt.plot(latencies,
         [med(("blocking", x, 10, 0), "time") for x in latencies],
         marker="o", label="Blocking")

for q in [1, 2, 4]:
    plt.plot(
        latencies,
        [med(("async", x, 10, q), "time") for x in latencies],
        marker="o", label=f"Async Q={q}"
    )

plt.xlabel("Artificial I/O latency (ms)")
plt.ylabel("Median total execution time (s)")
plt.title("D5: Blocking vs Asynchronous Snapshot Writing (K=10)")
plt.xticks(latencies)
plt.grid(True, alpha=0.3)
plt.legend()
plt.tight_layout()
plt.savefig("results/d5_blocking_vs_async.png", dpi=200)
plt.close()

# Graph 2: Queue size vs execution time, K=10.
plt.figure(figsize=(8, 5))

for latency in latencies:
    plt.plot(
        [1, 2, 4],
        [med(("async", latency, 10, q), "time") for q in [1, 2, 4]],
        marker="o", label=f"{latency} ms"
    )

plt.xlabel("Maximum pending snapshots (Q)")
plt.ylabel("Median total execution time (s)")
plt.title("D5: Effect of Queue Size on Execution Time (K=10)")
plt.xticks([1, 2, 4])
plt.grid(True, alpha=0.3)
plt.legend(title="I/O latency")
plt.tight_layout()
plt.savefig("results/d5_queue_execution_time.png", dpi=200)
plt.close()

# Graph 3: Queue size vs peak memory, K=10.
plt.figure(figsize=(8, 5))

for latency in latencies:
    plt.plot(
        [1, 2, 4],
        [med(("async", latency, 10, q), "memory") / 1024
         for q in [1, 2, 4]],
        marker="o", label=f"{latency} ms"
    )

plt.xlabel("Maximum pending snapshots (Q)")
plt.ylabel("Median peak memory (MiB)")
plt.title("D5: Effect of Queue Size on Peak Memory (K=10)")
plt.xticks([1, 2, 4])
plt.grid(True, alpha=0.3)
plt.legend(title="I/O latency")
plt.tight_layout()
plt.savefig("results/d5_queue_memory.png", dpi=200)
plt.close()

# Graph 4: Snapshot interval comparison.
plt.figure(figsize=(9, 5))

for mode, q, label in [
    ("blocking", 0, "Blocking"),
    ("async", 4, "Async Q=4")
]:
    for latency in latencies:
        plt.plot(
            [10, 20],
            [med((mode, latency, k, q), "time") for k in [10, 20]],
            marker="o",
            label=f"{label}, {latency} ms"
        )

plt.xlabel("Snapshot interval (K days)")
plt.ylabel("Median total execution time (s)")
plt.title("D5: Effect of Snapshot Interval")
plt.xticks([10, 20])
plt.grid(True, alpha=0.3)
plt.legend(fontsize=8)
plt.tight_layout()
plt.savefig("results/d5_snapshot_interval.png", dpi=200)
plt.close()

print("D5 graphs generated successfully:")
for name in [
    "d5_blocking_vs_async.png",
    "d5_queue_execution_time.png",
    "d5_queue_memory.png",
    "d5_snapshot_interval.png"
]:
    print("results/" + name)
