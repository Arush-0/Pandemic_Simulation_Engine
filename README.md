# Parallel Execution Engine

A multithreaded C++ implementation of a grid-based pandemic simulation, designed to explore parallel workload distribution and concurrent processing.

## Overview

This module extends the sequential disease simulation by distributing population-grid computations across multiple threads.

Instead of processing the entire population using a single execution thread, the simulation divides the grid into smaller workloads. Multiple threads process their assigned portions concurrently.

The objective is to improve computational performance while maintaining the correctness of simulation updates.

## Parallel Processing Architecture

The population is represented as a two-dimensional grid. During each simulation update, the grid is partitioned into independent regions that can be processed by different threads.

The implementation explores multiple workload distribution strategies.

### Grid Partitioning Strategies

**1. Row-wise Partitioning**

Divides the population grid into groups of rows. Each worker thread processes its assigned rows.

**2. Square-block Partitioning**

Divides the grid into smaller square-shaped regions. Each thread processes an assigned block.

**3. Interleaved-row Partitioning**

Distributes rows among threads in an interleaved pattern rather than assigning consecutive row ranges.

These strategies provide different approaches to distributing computational work across available threads.

## Thread Management

The implementation uses the standard C++ thread library to execute simulation workloads concurrently.

A thread pool is included to support worker-thread management and task execution.

The parallel execution workflow involves:
- Dividing the simulation grid into workloads.
- Assigning workloads to worker threads.
- Processing grid regions concurrently.
- Coordinating worker completion.
- Maintaining consistent simulation updates.

## Key Engineering Areas

- Multithreaded programming in C++.
- Thread creation and management.
- Parallel workload distribution.
- Two-dimensional grid partitioning.
- Thread-pool architecture.
- Concurrent simulation processing.
- Performance-oriented computation.

## Technology Stack

- **Programming Language:** C++
- **Build System:** CMake
- **Concurrency:** Standard C++ Thread Library
- **Thread Management:** Thread Pool
- **Testing:** C++ test framework integrated into the project

## Repository Structure

```text
.
├── include/
│   ├── CLI.h
│   ├── CSVWriter.h
│   ├── Grid.h
│   ├── Random.h
│   ├── Simulation.h
│   └── ThreadPool.h
├── src/
│   ├── CLI.cpp
│   ├── CSVWriter.cpp
│   ├── Grid.cpp
│   ├── Random.cpp
│   ├── Simulation.cpp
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

This module focuses on the use of multithreading and workload partitioning to accelerate computationally intensive grid-based simulations.

---

*Parallel Execution Engine — Concurrent processing for grid-based epidemic simulation.*