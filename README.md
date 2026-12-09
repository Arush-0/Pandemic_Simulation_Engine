# Pandemic Simulation Engine

A high-performance C++ simulation system for modelling infectious disease transmission across a two-dimensional population grid. The project explores sequential execution, parallel computing, asynchronous processing, performance benchmarking, and epidemiological analysis.

## Project Overview

Pandemic Simulation Engine models the spread of an infectious disease through a population. Each individual is represented by a cell in a two-dimensional grid, and the individual's health state evolves as the simulation progresses.

The system is designed to study disease transmission, population-level outcomes, and the computational performance of different simulation strategies.

The project brings together concepts from object-oriented programming, concurrent programming, performance engineering, and computational epidemiology.

## Core Simulation Model

The population is represented using a two-dimensional grid. Each cell represents one individual.

The simulation tracks the following health states:

- **Susceptible (S):** Individuals who can become infected.
- **Infected (I):** Individuals currently carrying the infection.
- **Recovered (R):** Individuals who have recovered from the disease.
- **Vaccinated (V):** Individuals who have received vaccination.
- **Deceased (D):** Individuals who have died due to the disease.

The simulation updates the population over successive time steps to model the progression of an epidemic.

## Key Capabilities

### Sequential Simulation
Implements the baseline simulation using a single execution thread. It manages population initialization, disease transmission, daily state transitions, and simulation output.

### Parallel Execution
Extends the simulation through multithreading. The population grid is divided into smaller workloads that can be processed concurrently.

Different workload distribution strategies are explored, including:
- Row-wise partitioning.
- Square-block partitioning.
- Interleaved-row partitioning.

### Asynchronous Processing
Introduces asynchronous execution for supporting tasks such as:
- Saving simulation snapshots in the background.
- Executing multiple simulation experiments.
- Managing asynchronous task completion.

This reduces unnecessary blocking of the primary simulation workflow.

### Performance Benchmarking
Evaluates the computational performance of different execution configurations.

The analysis includes:
- Execution time.
- Parallel speedup.
- Parallel efficiency.
- Thread-count comparison.
- Grid partitioning strategies.
- Scheduling and chunk-size configurations.
- Asynchronous processing overhead.
- Strong and weak scaling analysis.

### Epidemiological Analysis
Investigates how different disease parameters and intervention strategies influence epidemic progression.

The experiments include:
- Infection probability.
- Vaccination.
- Mask-related interventions.
- Lockdown measures.
- Comparison with the SIRD epidemic model.

## Technology Stack

- **Programming Language:** C++
- **Build System:** CMake
- **Concurrency:** Standard C++ Thread Library
- **Asynchronous Execution:** C++ Future and Async Facilities
- **Data Output:** CSV
- **Version Control:** Git and GitHub

## Repository Structure

```text
Pandemic-Simulation-Engine/
├── include/
│   ├── CLI.h
│   ├── CSVWriter.h
│   ├── Grid.h
│   ├── Random.h
│   └── Simulation.h
├── src/
│   ├── CLI.cpp
│   ├── CSVWriter.cpp
│   ├── Grid.cpp
│   ├── Random.cpp
│   ├── Simulation.cpp
│   └── main.cpp
├── tests/
│   └── test.cpp
├── report/
├── CMakeLists.txt
├── README.md
└── .gitignore
```

Additional modules, scripts, experiment outputs, and benchmarking files are maintained in their respective development branches.

## Build and Execution

### Prerequisites

- C++ compiler with C++17 support.
- CMake.
- Git.

### Clone the Repository

```bash
git clone https://github.com/Arush-0/oopd-a3.git
cd oopd-a3
```

### Configure the Build

```bash
cmake -S . -B build
```

### Compile the Project

```bash
cmake --build build -j2
```

### Run Tests

```bash
ctest --test-dir build --output-on-failure
```

The available executable and test targets depend on the checked-out branch and its CMake configuration.

## Development Architecture

The project is organized into separate development branches, each focusing on a specific technical area.

| Branch | Focus Area |
|---|---|
| `main` | Sequential Simulation |
| `feature/parallel-execution` | Parallel Execution |
| `feature/asynchronous-processing` | Asynchronous Processing |
| `analysis/performance-benchmarking` | Performance Benchmarking |
| `analysis/epidemiological-modelling` | Epidemiological Analysis |

## Engineering Objectives

- Model infectious disease transmission over a population grid.
- Explore sequential and concurrent simulation strategies.
- Apply multithreading to computational workloads.
- Use asynchronous execution for background operations.
- Evaluate scalability and parallel performance.
- Study the effect of intervention parameters on epidemic progression.
- Compare grid-based simulation outcomes with an analytical epidemic model.

## Project Information

- **Developer:** Arush Samanth
- **Programme:** M.Tech, Computer Science and Engineering
- **Institution:** IIIT Delhi
- **Course Context:** CSE600

---

*Pandemic Simulation Engine — Exploring Concurrent Computing and Computational Epidemiology.*