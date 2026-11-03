import csv
import statistics
import matplotlib.pyplot as plt

data = {}

with open("results/d2_weak_scaling.csv", newline="") as f:
    for row in csv.DictReader(f):
        p = int(row["threads"])
        data.setdefault(p, []).append(float(row["time_seconds"]))

threads = sorted(data)
medians = {p: statistics.median(data[p]) for p in threads}
baseline = medians[1]

efficiencies = [baseline / medians[p] * 100 for p in threads]

print("\nD2 WEAK SCALING RESULTS")
print("-" * 75)
print(f"{'Threads':>8} {'Median(s)':>12} {'Min(s)':>12} "
      f"{'Max(s)':>12} {'Efficiency':>14}")

for p in threads:
    print(f"{p:8d} {medians[p]:12.4f} "
          f"{min(data[p]):12.4f} {max(data[p]):12.4f} "
          f"{baseline / medians[p] * 100:13.2f}%")

plt.figure(figsize=(9, 5))
plt.plot(threads, [medians[p] for p in threads], marker="o")
plt.xlabel("Number of Threads")
plt.ylabel("Median Execution Time (seconds)")
plt.title("D2: Weak Scaling — Execution Time")
plt.xticks(threads)
plt.grid(True)
plt.tight_layout()
plt.savefig("results/d2_execution_time.png", dpi=300)
plt.close()

plt.figure(figsize=(9, 5))
plt.plot(threads, efficiencies, marker="o")
plt.xlabel("Number of Threads")
plt.ylabel("Weak Scaling Efficiency (%)")
plt.title("D2: Weak Scaling — Efficiency")
plt.xticks(threads)
plt.ylim(0, 110)
plt.grid(True)
plt.tight_layout()
plt.savefig("results/d2_efficiency.png", dpi=300)
plt.close()

print("\nGraphs generated:")
print("results/d2_execution_time.png")
print("results/d2_efficiency.png")
