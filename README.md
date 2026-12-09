# Asynchronous Processing Engine

A C++ implementation exploring asynchronous execution, background snapshot generation, and concurrent experiment processing in a grid-based pandemic simulation.

## Overview

This module introduces asynchronous processing into the pandemic simulation system.

The objective is to execute supporting operations independently while the primary simulation continues its execution. This reduces unnecessary blocking and provides a foundation for managing background computational tasks.

## Asynchronous Execution

Asynchronous programming allows tasks to execute independently of the main execution flow.

This module explores asynchronous operations for:

- Saving simulation snapshots in the background.
- Running multiple simulation experiments.
- Managing the completion of asynchronous tasks.
- Coordinating background operations with simulation execution.

## Background Snapshot Processing

Simulation snapshots provide a way to preserve the state of the population during execution.

Snapshot processing is designed to execute independently of the primary simulation workflow, reducing the need for the simulation to wait for every supporting operation.

## Parameter Sweep Processing

Parameter sweeps allow multiple simulation experiments to be performed using different parameter configurations.

The implementation includes a parameter sweep module to support the execution and management of multiple experimental configurations.

## Thread Management

The project uses a thread-pool component to support worker-thread management and task execution.

Asynchronous processing and thread management provide mechanisms for handling independent computational tasks.

## Key Engineering Areas

- Asynchronous programming in C++.
- Background task execution.
- Future-based task management.
- Concurrent experiment processing.
- Simulation snapshot generation.
- Parameter sweep execution.
- Thread-pool architecture.

## Technology Stack

- **Programming Language:** C++
- **Build System:** CMake
- **Concurrency:** Standard C++ Thread Library
- **Asynchronous Execution:** C++ Future and Async Facilities
- **Data Output:** CSV

## Repository Structure

```text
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
│   └── main.cpp
├── scripts/
│   └── test_parallel.sh
├── tests/
│   └── test.cpp
├── CMakeLists.txt
├── README.md
└── .gitignore
```

## Build Instructions

### Configure

```bash
cmake -S . -B build
```

### Build

```bash
cmake --build build -j2
```

### Run Tests

```bash
ctest --test-dir build --output-on-failure
```

## Project Focus

This module explores how asynchronous execution can improve the organization of supporting tasks in computational simulations, particularly snapshot generation and multiple experiment execution.

---

*Asynchronous Processing Engine — Background execution for computational simulation workflows.*