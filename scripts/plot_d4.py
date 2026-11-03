import csv
import statistics
import matplotlib.pyplot as plt

data = {}

with open("results/d4_parallelism.csv", newline="") as f:
    for row in csv.DictReader(f):
        key = (int(row["runs_at_once"]), int(row["threads_per_run"]))
        data.setdefault(key, []).append(float(row["total_seconds"]))

configs = [(1, 14), (2, 7), (7, 2), (14, 1)]

print("\nD4: PARALLELISM WITHIN RUN VS ACROSS RUNS")
print("-" * 85)
print(f"{'Runs × Threads':18s} {'Median (s)':>12s} {'Min (s)':>12s} {'Max (s)':>12s} {'Runs/sec':>12s}")

labels = []
times = []
throughputs = []

for runs, threads in configs:
    values = data[(runs, threads)]
    median = statistics.median(values)
    throughput = 32 / median

    labels.append(f"{runs} x {threads}")
    times.append(median)
    throughputs.append(throughput)

    print(
        f"{runs} x {threads:<13d} "
        f"{median:12.4f} {min(values):12.4f} "
        f"{max(values):12.4f} {throughput:12.4f}"
    )

plt.figure(figsize=(8, 5))
plt.bar(labels, times)
plt.xlabel("Concurrent runs × Threads per run")
plt.ylabel("Median total completion time (seconds)")
plt.title("D4: Total Time for 32 Independent Simulations")
plt.grid(axis="y")
plt.tight_layout()
plt.savefig("results/d4_total_time.png", dpi=300)
plt.close()

plt.figure(figsize=(8, 5))
plt.bar(labels, throughputs)
plt.xlabel("Concurrent runs × Threads per run")
plt.ylabel("Throughput (runs per second)")
plt.title("D4: Simulation Throughput")
plt.grid(axis="y")
plt.tight_layout()
plt.savefig("results/d4_throughput.png", dpi=300)
plt.close()

print("\nGraphs saved:")
print("results/d4_total_time.png")
print("results/d4_throughput.png")
