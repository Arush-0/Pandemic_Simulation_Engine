# Epidemiological Modelling and Experimental Analysis

A computational epidemiology module for investigating infectious disease transmission, evaluating intervention strategies, and comparing grid-based simulation outcomes with the SIRD epidemic model.

## Overview

This module investigates how different epidemiological parameters and intervention strategies influence the spread of infectious diseases across a simulated population.

The system uses a grid-based pandemic simulation to study disease progression under different configurations and compare the resulting population-level trends.

The experiments focus on infection probability, vaccination, preventive measures, lockdown interventions, and comparison with a compartmental epidemic model.

## Experimental Parameters

### Infection Probability

Investigates how changes in infection probability influence disease transmission and epidemic progression.

### Vaccination

Evaluates how vaccination affects the spread of infection and the resulting population health trends.

### Mask Interventions

Studies the effect of mask-related interventions on disease transmission.

### Lockdown Interventions

Examines how lockdown measures influence the spread of infection and epidemic progression.

## Epidemiological Analysis

The experiments evaluate disease progression under different parameter configurations.

The generated results include:

- Average epidemic progression curves.
- Daily population statistics.
- Seed-based experiment summaries.
- Infection probability analysis.
- Vaccination analysis.
- Intervention analysis.

Multiple simulation configurations and random seeds are used to study the variation in epidemic outcomes.

## SIRD Model Comparison

The module includes a comparison between the grid-based simulation and the SIRD epidemic model.

SIRD divides the population into four compartments:

- **S – Susceptible:** Individuals who can become infected.
- **I – Infected:** Individuals currently carrying the infection.
- **R – Recovered:** Individuals who have recovered.
- **D – Deceased:** Individuals who have died due to the disease.

The comparison helps examine how the grid-based simulation behaves relative to a compartmental epidemic model.

## Experimental Outputs

The `results/` directory contains generated experimental data and visualizations, including:

- Epidemic progression plots.
- Infection probability analysis.
- Vaccination analysis.
- Intervention analysis.
- Grid-based versus SIRD comparison.
- CSV summaries and experimental statistics.

The `scripts/` directory contains utilities for running experiments, generating plots, and performing the SIRD comparison.

## Technology Stack

- **Programming Language:** C++
- **Build System:** CMake
- **Concurrency:** Standard C++ Thread Library
- **Asynchronous Execution:** C++ Async Facilities
- **Experimental Data:** CSV
- **Analysis and Visualization:** Python scripts
- **Epidemiological Model:** SIRD

## Repository Structure

```text id="ps6j0z"
.
├── include/
│   ├── CLI.h
│   ├── CSVWriter.h
│   ├── Grid.h
│   ├── ParameterSweep.h
│   ├── Random.h
│   ├── Simulation.h
│   ├── SnapshotWriter.h
│   └── ThreadPool.h
├── src/
│   ├── CLI.cpp
│   ├── CSVWriter.cpp
│   ├── Grid.cpp
│   ├── ParameterSweep.cpp
│   ├── Random.cpp
│   ├── Simulation.cpp
│   ├── SnapshotWriter.cpp
│   ├── ThreadPool.cpp
│   ├── benchmark.cpp
│   └── main.cpp
├── scripts/
├── results/
├── tests/
├── CMakeLists.txt
├── README.md
└── .gitignore
```

## Build Instructions

### Configure

```bash id="pw0kps"
cmake -S . -B build
```

### Build

```bash id="v4q0ge"
cmake --build build -j2
```

### Run Tests

```bash id="j7m2rr"
ctest --test-dir build --output-on-failure
```

## Project Focus

This module focuses on computational epidemiology, experimental analysis, intervention evaluation, and comparison of simulation-based epidemic outcomes with a compartmental disease model.

---

*Epidemiological Modelling and Experimental Analysis — Computational investigation of infectious disease dynamics.*