# Part C – Asynchronous Operations

## Project Information

- **Student Name:** Arush Samanth
- **Roll Number:** MT26030
- **Programme:** M.Tech, Computer Science and Engineering
- **Institution:** IIIT Delhi
- **Course:** CSE600
- **Assignment:** 3
- **Part:** C – Asynchronous Operations

## Overview

This part focuses on using asynchronous operations in the pandemic simulation.

The main objective is to perform additional tasks in the background while the main simulation continues running.

## Asynchronous Operations

Asynchronous programming allows certain tasks to execute independently instead of making the main execution wait for them to finish.

In this part, asynchronous operations are explored for tasks such as:

- Saving simulation snapshots in the background.
- Running multiple simulation experiments.
- Managing the completion of asynchronous tasks.

## Key Objectives

- Introduce asynchronous operations into the simulation.
- Perform snapshot saving without unnecessarily blocking the main simulation.
- Run multiple experiments using asynchronous execution.
- Understand how background tasks affect overall execution.

## Technologies Used

- C++
- CMake
- Asynchronous Programming
- Standard C++ Future and Async Facilities

## Build Instructions

Configure the project:

    cmake -S . -B build

Build the project:

    cmake --build build -j2

## Branch Information

- **Branch:** `Part-C`
- **Part:** Asynchronous Operations

This branch contains the implementation and related files for Part C of CSE600 Assignment 3.
