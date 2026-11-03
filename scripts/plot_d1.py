import csv
import statistics
import matplotlib.pyplot as plt

data = {}

with open("results/d1_strong_scaling.csv", newline="") as f:
    for row in csv.DictReader(f):
        threads = int(row["threads"])
        elapsed = float(row["time_seconds"])
        data.setdefault(threads, []).append(elapsed)

threads = sorted(data)
baseline = statistics.median(data[1])

speedups = []
efficiencies = []

for p in threads:
    median_time = statistics.median(data[p])
    speedup = baseline / median_time

    speedups.append(speedup)
    efficiencies.append(speedup / p * 100)

plt.figure(figsize=(9, 5))
plt.plot(threads, speedups, marker="o")
plt.xlabel("Number of Threads")
plt.ylabel("Speedup")
plt.title("D1: Strong Scaling — Speedup")
plt.xticks(threads)
plt.grid(True)
plt.tight_layout()
plt.savefig("results/d1_speedup.png", dpi=300)
plt.close()

plt.figure(figsize=(9, 5))
plt.plot(threads, efficiencies, marker="o")
plt.xlabel("Number of Threads")
plt.ylabel("Parallel Efficiency (%)")
plt.title("D1: Strong Scaling — Parallel Efficiency")
plt.xticks(threads)
plt.ylim(0, 110)
plt.grid(True)
plt.tight_layout()
plt.savefig("results/d1_efficiency.png", dpi=300)
plt.close()

print("Generated:")
print("results/d1_speedup.png")
print("results/d1_efficiency.png")
