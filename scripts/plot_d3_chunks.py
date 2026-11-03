import csv
import statistics
import matplotlib.pyplot as plt

data = {}

with open("results/d3_chunk_sizes.csv", newline="") as f:
    for row in csv.DictReader(f):
        chunks = int(row["chunks"])
        data.setdefault(chunks, []).append(float(row["time_seconds"]))

chunks = sorted(data)
medians = [statistics.median(data[c]) for c in chunks]

print("\nD3.1 CHUNK SIZE RESULTS")
print("-" * 65)
print(f"{'Chunks':>10} {'Median(s)':>14} {'Min(s)':>14} {'Max(s)':>14}")

for c in chunks:
    print(f"{c:10d} {statistics.median(data[c]):14.6f} "
          f"{min(data[c]):14.6f} {max(data[c]):14.6f}")

best = min(chunks, key=lambda c: statistics.median(data[c]))
print(f"\nBest chunk count: {best}")
print(f"Best median time: {statistics.median(data[best]):.6f} seconds")

plt.figure(figsize=(9, 5))
plt.plot(chunks, medians, marker="o")
plt.xlabel("Number of Chunks")
plt.ylabel("Median Execution Time (seconds)")
plt.title("D3.1: Effect of Chunk Size on Performance")
plt.xticks(chunks)
plt.grid(True)
plt.tight_layout()
plt.savefig("results/d3_chunk_sizes.png", dpi=300)
plt.close()

print("\nGraph saved: results/d3_chunk_sizes.png")
