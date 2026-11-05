# Part B – Parallel Simulation

## Project Information

- **Student Name:** Arush Samanth
- **Roll Number:** MT26030
- **Programme:** M.Tech, Computer Science and Engineering
- **Institution:** IIIT Delhi
- **Course:** CSE600
- **Assignment:** 3
- **Part:** B – Parallel Simulation

## Overview

This part focuses on extending the sequential pandemic simulation using parallel programming.

The main objective is to use multiple threads to process different portions of the population grid simultaneously and reduce the simulation's execution time.

## Parallel Simulation

The population is represented as a two-dimensional grid. Instead of processing the complete grid using a single thread, the work is divided among multiple threads.

Each thread processes its assigned portion of the grid during the simulation update.

## Grid Division Methods

Different grid division approaches are explored:

- **Row-wise Division:** Divides the grid into groups of rows.
- **Square Block Division:** Divides the grid into smaller square blocks.
- **Interleaved Row Division:** Distributes rows among threads in an interleaved manner.

These approaches are studied to understand how work distribution affects parallel performance.

## Key Objectives

- Introduce multithreading into the simulation.
- Divide the population grid among multiple threads.
- Explore different grid division methods.
- Study the effect of thread count on execution time.
- Maintain correct simulation updates during parallel execution.

## Technologies Used

- C++
- CMake
- Multithreading
- Standard C++ Thread Library

## Build Instructions

Configure the project:

    cmake -S . -B build

Build the project:

    cmake --build build -j2

## Branch Information

- **Branch:** `Part-B`
- **Part:** Parallel Simulation

This branch contains the implementation and related files for Part B of CSE600 Assignment 3.
