# Part D – Performance Evaluation

## Project Information

- **Student Name:** Arush Samanth
- **Roll Number:** MT26030
- **Programme:** M.Tech, Computer Science and Engineering
- **Institution:** IIIT Delhi
- **Course:** CSE600
- **Assignment:** 3
- **Part:** D – Performance Evaluation

## Overview

This part focuses on evaluating the performance of the pandemic simulation.

The main objective is to analyse how different execution configurations affect simulation time and the benefits of parallel and asynchronous execution.

## Performance Evaluation

The experiments focus on comparing simulation performance under different configurations.

The analysis includes:

- Execution time.
- Speedup.
- Parallel efficiency.
- Different thread counts.
- Different grid division methods.
- Scheduling and chunk-size configurations.
- Performance of asynchronous snapshot operations.

## Scaling Analysis

Scaling experiments help understand how the simulation performs when the number of threads or the problem size changes.

- **Strong Scaling:** Studies execution time when the number of threads increases while keeping the problem size fixed.
- **Weak Scaling:** Studies performance when the problem size increases along with the number of threads.

## Key Objectives

- Measure simulation execution time.
- Compare sequential and parallel performance.
- Analyse speedup and efficiency.
- Study the impact of thread count and work distribution.
- Understand the performance impact of asynchronous operations.

## Technologies Used

- C++
- CMake
- Multithreading
- Asynchronous Programming
- Performance Benchmarking

## Build Instructions

Configure the project:

    cmake -S . -B build

Build the project:

    cmake --build build -j2

## Branch Information

- **Branch:** `Part-D`
- **Part:** Performance Evaluation

This branch contains the implementation and related files for Part D of CSE600 Assignment 3.
