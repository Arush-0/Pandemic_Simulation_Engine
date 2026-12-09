# Performance Benchmarking and Analysis

A performance evaluation framework for studying the computational efficiency, scalability, and execution behaviour of a parallel and asynchronous pandemic simulation system.

## Overview

This module evaluates the performance of the grid-based pandemic simulation under different execution configurations.

The primary objective is to understand how parallel processing, workload distribution, thread count, and asynchronous operations influence execution time and computational efficiency.

The benchmarking experiments provide quantitative measurements for comparing different simulation configurations.

## Performance Metrics

The evaluation focuses on the following metrics:

### Execution Time

Measures the time required to complete a simulation or computational workload.

### Speedup

Measures the performance improvement achieved by parallel execution compared with sequential execution.

\[
Speedup = \frac{T_{sequential}}{T_{parallel}}
\]

### Parallel Efficiency

Measures how effectively the available processing threads contribute to parallel execution.

\[
Efficiency = \frac{Speedup}{Number\ of\ Threads}
\]

## Benchmarking Areas

### Thread Count Analysis

Studies how execution time and parallel efficiency change with different numbers of worker threads.

### Grid Partitioning Analysis

Evaluates the effect of different workload distribution strategies, including:

- Row-wise partitioning.
- Square-block partitioning.
- Interleaved-row partitioning.

### Scheduling and Chunk-Size Analysis

Investigates how workload scheduling and chunk-size configurations influence execution performance.

### Asynchronous Processing Analysis

Evaluates the execution behaviour of asynchronous snapshot operations and compares blocking and asynchronous processing approaches.

## Scaling Analysis

### Strong Scaling

Studies how execution time changes when the number of threads increases while the total problem size remains fixed.

### Weak Scaling

Studies how performance changes when the problem size increases along with the number of processing threads.

## Experimental Results

This module maintains generated benchmark results, including:

- Execution-time measurements.
- Speedup and efficiency plots.
- Thread-count comparisons.
- Grid partitioning comparisons.
- Chunk-size and scheduling experiments.
- Asynchronous processing measurements.

The `results/` directory contains the generated plots and CSV data used for performance analysis.

## Analysis and Visualization

The `scripts/` directory contains execution and plotting utilities used to run benchmark configurations and generate visual representations of the results.

The generated outputs support quantitative comparison across different configurations.

## Technology Stack

- **Programming Language:** C++
- **Build System:** CMake
- **Concurrency:** Standard C++ Thread Library
- **Asynchronous Execution:** C++ Async Facilities
- **Data Storage:** CSV
- **Visualization:** Python plotting scripts
- **Benchmarking:** Execution-time and scalability analysis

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

This module focuses on performance engineering, computational scalability, workload distribution, and quantitative evaluation of parallel and asynchronous simulation techniques.

---

*Performance Benchmarking and Analysis — Measuring scalability and computational efficiency.*