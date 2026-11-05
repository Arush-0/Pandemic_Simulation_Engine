# Parallel and Asynchronous Simulation of Pandemic Spread

## Project Information

- **Student Name:** Arush Samanth
- **Roll Number:** MT26030
- **Programme:** M.Tech, Computer Science and Engineering
- **Institution:** IIIT Delhi
- **Course:** CSE600
- **Assignment:** 3

## Project Overview

This project focuses on simulating the spread of an infectious disease through a population. It explores sequential execution, parallel programming, asynchronous operations and performance evaluation.

The population is represented as a two-dimensional grid, where each cell represents one person.

## Disease States

Each person can be in one of the following states:

- **S – Susceptible:** Can become infected.
- **I – Infected:** Currently infected.
- **R – Recovered:** Has recovered from the disease.
- **V – Vaccinated:** Has been vaccinated.
- **D – Deceased:** Has died.

## Assignment Parts

The assignment is divided into five parts, maintained in separate Git branches.

| Branch | Part | Description |
|---|---|---|
| `main` | Part A | Sequential Simulation |
| `Part-B` | Part B | Parallel Simulation |
| `Part-C` | Part C | Asynchronous Operations |
| `Part-D` | Part D | Performance Evaluation |
| `Part-E` | Part E | Epidemic Experiments |

### Part A – Sequential Simulation

This part implements the basic disease simulation using a single thread. It handles population initialization, daily state updates, disease spread and saving simulation results.

### Part B – Parallel Simulation

This part extends the simulation using multiple threads. The population grid is divided into smaller sections so that different threads can process the simulation in parallel.

Different grid division and scheduling approaches are explored.

### Part C – Asynchronous Operations

This part introduces asynchronous operations for tasks such as saving simulation snapshots and running multiple experiments.

The objective is to perform background tasks without unnecessarily blocking the main simulation.

### Part D – Performance Evaluation

This part evaluates the performance of the simulation using different configurations.

It studies execution time, speedup, efficiency, thread count, grid division, scheduling and the effect of asynchronous operations.

### Part E – Epidemic Experiments

This part studies how different factors affect disease spread.

The experiments include changes in infection probability, vaccination, masks and lockdown. The simulation is also compared with a standard SIRD epidemic model.

## Technologies Used

- C++
- CMake
- Multithreading
- Asynchronous Programming
- CSV for storing simulation results
- Git and GitHub

## Build Instructions

Make sure CMake and a compatible C++ compiler are installed.

Clone the repository:

    git clone https://github.com/Arush-0/oopd-a3.git
    cd oopd-a3

Configure the project:

    cmake -S . -B build

Build the project:

    cmake --build build -j2

## Switching Between Parts

Use the following commands to switch between assignment branches:

    git switch main
    git switch Part-B
    git switch Part-C
    git switch Part-D
    git switch Part-E

Each branch contains the implementation and README for its respective part.
