import csv
import statistics
import matplotlib.pyplot as plt

data = {}

with open("results/d3_divisions.csv", newline="") as f:
    for row in csv.DictReader(f):
        division = row["division"]
        data.setdefault(division, []).append(float(row["time_seconds"]))

print("\nD3.2 DIVISION COMPARISON")
print("-" * 55)

for division, times in data.items():
    print(
        f"{division:15s} "
        f"median={statistics.median(times):.6f}s "
        f"min={min(times):.6f}s "
        f"max={max(times):.6f}s"
    )

divisions = ["rows", "blocks", "interleaved"]
medians = [statistics.median(data[d]) for d in divisions]

plt.figure(figsize=(8, 5))
plt.bar(divisions, medians)
plt.xlabel("Grid Division Strategy")
plt.ylabel("Median Execution Time (seconds)")
plt.title("D3.2: Comparison of Grid Division Strategies")
plt.grid(axis="y")
plt.tight_layout()
plt.savefig("results/d3_divisions.png", dpi=300)
plt.close()

print("\nGraph saved: results/d3_divisions.png")
