import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
from pathlib import Path

# Parameters matching the grid experiment
N = 1000 * 1000
I0 = 10.0
S0 = N - I0
R0 = 0.0
D0 = 0.0

gamma = 1.0 / 7.0
mu = 0.01
beta_sir = 8 * 0.08

dt = 0.1
max_days = 2000
steps = int(max_days / dt)

# SIRD differential equations
def derivatives(state):
    S, I, R, D = state

    infection = beta_sir * S * I / N
    removal = gamma * I

    return np.array([
        -infection,
        infection - removal,
        (1 - mu) * removal,
        mu * removal
    ])

# RK4 numerical integration
state = np.array([S0, I0, R0, D0], dtype=float)
sir_records = []

for step in range(steps + 1):
    day = step * dt

    if step % 10 == 0:
        sir_records.append([day, *state])

    if state[1] < 0.5:
        break

    k1 = derivatives(state)
    k2 = derivatives(state + dt * k1 / 2)
    k3 = derivatives(state + dt * k2 / 2)
    k4 = derivatives(state + dt * k3)

    state += dt * (k1 + 2*k2 + 2*k3 + k4) / 6
    state = np.maximum(state, 0)

sir = pd.DataFrame(
    sir_records,
    columns=["day", "S", "I", "R", "D"]
)

sir.to_csv("results/e5_sird_results.csv", index=False)

# Load E1 average grid curves
grid = pd.read_csv("results/e1_daily_statistics.csv")

print("Grid CSV columns:", list(grid.columns))
print("SIRD simulation completed.")
print("SIRD peak infections:", round(sir["I"].max()))
print("SIRD peak day:", sir.loc[sir["I"].idxmax(), "day"])
print("SIRD final deaths:", round(sir["D"].iloc[-1]))

# Save SIRD-only plot for initial inspection
fig, ax = plt.subplots(figsize=(10, 6))

for column, label in [
    ("S", "Susceptible"),
    ("I", "Infected"),
    ("R", "Recovered"),
    ("D", "Deaths")
]:
    ax.plot(sir["day"], sir[column], label=label)

ax.set_xlabel("Day")
ax.set_ylabel("Population")
ax.set_title("Standard SIRD Model")
ax.legend()
ax.grid(True, alpha=0.3)

fig.tight_layout()
fig.savefig("results/e5_sird_curves.png", dpi=200)
plt.close(fig)

print("Saved results/e5_sird_results.csv")
print("Saved results/e5_sird_curves.png")
