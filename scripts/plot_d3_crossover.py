import csv
import statistics
import matplotlib.pyplot as plt

measurements = {}

with open("results/d3_crossover.csv", newline="") as f:
    for row in csv.DictReader(f):
        key = (int(row["grid_size"]), row["mode"])
        measurements.setdefault(key, []).append(float(row["time_seconds"]))

grid_sizes = sorted({key[0] for key in measurements})
modes = ["sequential", "thread-per-day", "thread-pool"]
medians = {mode: [] for mode in modes}

print("\nD3.3 MEDIAN EXECUTION TIMES")
print("-" * 65)
print(f"{'Grid':>8} {'Sequential':>14} {'Thread/day':>14} {'Thread pool':>14}")

for grid in grid_sizes:
    values = []
    for mode in modes:
        median = statistics.median(measurements[(grid, mode)])
        medians[mode].append(median)
        values.append(median)

    print(f"{grid:8d} {values[0]:14.6f} {values[1]:14.6f} {values[2]:14.6f}")

print("\nCROSSOVER POINTS")
for mode in ["thread-per-day", "thread-pool"]:
    crossover = next(
        (grid for grid in grid_sizes
         if statistics.median(measurements[(grid, mode)]) <
            statistics.median(measurements[(grid, "sequential")])),
        None
    )
    print(f"{mode}: {crossover if crossover else 'Not found'}")

plt.figure(figsize=(9, 5.5))
for mode in modes:
    plt.plot(grid_sizes, medians[mode], marker="o", label=mode)

plt.xlabel("Grid size (N × N)")
plt.ylabel("Median execution time (seconds)")
plt.title("D3.3: Sequential vs Thread-per-day vs Thread Pool")
plt.xticks(grid_sizes)
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig("results/d3_crossover.png", dpi=300)
plt.close()

print("\nGraph saved: results/d3_crossover.png")
