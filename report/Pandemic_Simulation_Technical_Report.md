# Pandemic Simulation Engine — Technical Report
## Parallel and Asynchronous Simulation of Pandemic Spread
**Student Name:** Arush Samanth  

**Roll Number:** MT26030  

**Programme:** M.Tech, Computer Science and Engineering  

**Institution:** IIIT Delhi  



---


## Abstract
In this project, we developed a computer-based simulation to understand how a disease spreads through a population. The population is represented as a two-dimensional grid, where each cell represents one person. Every person can be in one of five states: Susceptible (S), Infected (I), Recovered (R), Vaccinated (V) or Deceased (D).


We started with a basic single-threaded implementation and gradually extended it using parallel and asynchronous programming. We also performed different experiments to understand how the simulation behaves when we change parameters such as infection probability, vaccination rate and lockdown settings.


Along with studying disease spread, we measured how different programming techniques affect execution time and overall performance. This report explains our implementation, experiments, results and the observations made during each part of the project.


---


## 1. Introduction
The main aim of this project is to simulate how an infectious disease spreads among people and understand how parallel programming can make such simulations faster.


For this, we use a two-dimensional grid in which every cell represents one person. Each person can interact with the eight people surrounding them. If some of these neighbours are infected, a susceptible person may also become infected based on the infection probability.


We first implemented the simulation using a single thread. After that, we introduced multiple threads and asynchronous operations to improve performance and handle tasks such as saving simulation snapshots.


The system is organized into five technical components:


1. **Sequential Simulation — Sequential Simulation:** Building the basic simulation, accepting input parameters and saving daily results in a CSV file.

2. **Parallel Execution — Parallel Simulation:** Using multiple threads and different ways of dividing the grid to perform the simulation faster.

3. **Asynchronous Processing — Asynchronous Operations:** Saving simulation snapshots in the background and running multiple parameter experiments asynchronously.

4. **Performance Benchmarking — Performance Evaluation:** Comparing execution times, speedup, efficiency, scheduling methods and snapshot performance.

5. **Epidemiological Analysis — Epidemic Experiments:** Studying how infection probability, vaccination, masks and lockdown affect the spread of the disease.


### 1.1 Objectives
The main objectives of this project are:


- To build a simulation that represents the spread of a disease over a population.

- To correctly update the health status of every individual.

- To make the simulation work with multiple threads.

- To use asynchronous operations for tasks that do not need to block the main simulation.

- To compare the performance of sequential and parallel implementations.

- To understand how factors such as vaccination and infection probability affect disease spread.

- To compare the simulation results with standard epidemic models.


### 1.2 Project Organization
We maintained separate Git branches for the different technical components. Each branch contains the implementation related to that particular part.

| Git Branch | Technical Module |
|---|---|
| `main` | Sequential Simulation |
| `feature/parallel-execution` | Parallel Execution |
| `feature/asynchronous-processing` | Asynchronous Processing |
| `analysis/performance-benchmarking` | Performance Benchmarking |
| `analysis/epidemiological-modelling` | Epidemiological Analysis |

This organization helped us maintain and develop each part separately.


## 2. Problem Formulation and Mathematical Model
### 2.1 Population Grid
We represent the population using a two-dimensional grid of size $N \times N$. Each cell represents one individual.


For example, a grid of size 1000 × 1000 contains 1,000,000 individuals.


Every individual can be in one of the following five states:

| State | Meaning |
|---|---|
| S | Susceptible – A person who can get infected. |
| I | Infected – A person who currently has the disease. |
| R | Recovered – A person who has recovered from the disease. |
| V | Vaccinated – A person who has been vaccinated. |
| D | Deceased – A person who has died due to the disease. |

Each person interacts with their eight surrounding neighbours: top, bottom, left, right and the four diagonal neighbours.


The grid does not wrap around. This means that cells at the boundaries have fewer neighbours because positions outside the grid are ignored.


### 2.2 Infection Probability
The possibility of infection depends on the number of infected neighbours around a susceptible person.


If a susceptible person has $k$ infected neighbours, the probability of getting infected is calculated using:


```math

P(k)=1-(1-\beta_{\mathrm{eff}})^k

```


Where:


- $P(k)$ is the probability of infection.

- $k$ is the number of infected neighbours.

- $\beta_{\mathrm{eff}}$ is the effective infection probability.


As the number of infected neighbours increases, the chance of infection also increases.


For example, if there are no infected neighbours, the probability of infection is zero. If more neighbours are infected, the probability becomes higher.


### 2.3 Effective Infection Probability
The infection probability can change depending on whether masks and lockdown are active.


It is calculated as:


```math

\beta_{\mathrm{eff}} =

\beta \times m \times

\begin{cases}

\lambda, & \text{if lockdown is active}\\

1, & \text{otherwise}

\end{cases}

```


Here:


- $\beta$ represents the basic infection probability.

- $m$ represents the mask multiplier.

- $\lambda$ represents the lockdown multiplier.


When masks are enabled, the mask multiplier changes the infection probability. When lockdown is active, the lockdown multiplier further reduces it.


For example, with $\beta=0.08$, $m=1$ and $\lambda=0.3$:


```math

\beta_{\mathrm{eff}}=0.08 \times 1 \times 0.3

```


```math

\beta_{\mathrm{eff}}=0.024

```


This means that the effective infection probability becomes lower when lockdown is active.


### 2.4 Disease Progression
When a susceptible individual gets infected, their state changes from S to I.


An infected individual remains in the infected state for the configured infection duration. After completing this duration, the individual has two possible outcomes:


- **Recovery:** The individual moves from I to R.

- **Death:** The individual moves from I to D, depending on the configured mortality probability.


Vaccinated, recovered and deceased individuals do not become susceptible again in this simulation.


The main state transitions are:


```math

S \rightarrow I

```


```math

I \rightarrow R

```


```math

I \rightarrow D

```


### 2.5 Vaccination
Vaccination is applied during the initial population setup.


The vaccination fraction decides what portion of the total population starts in the vaccinated state.


For example, if the grid contains 10,000 individuals and the vaccination fraction is 0.10, then 1,000 individuals are initially vaccinated.


These vaccinated individuals are not treated as susceptible during the simulation.


### 2.6 Lockdown Mechanism
The simulation uses two thresholds to control lockdown activation and deactivation.

| Parameter | Default value |
|---|---:|
| Lockdown activation threshold | 0.02 |
| Lockdown deactivation threshold | 0.005 |
| Lockdown multiplier | 0.3 |

Lockdown becomes active when the infected population fraction goes above the activation threshold.


It becomes inactive when the infected population fraction falls below the deactivation threshold.


Using two different thresholds helps avoid frequent switching between lockdown and normal conditions when the infected fraction is close to a single threshold.


### 2.7 Default Simulation Parameters
The following table shows the default values used in the simulation.

| Parameter | Default value |
|---|---:|
| Grid size | 1000 × 1000 |
| Maximum simulation days | 200 |
| Infection probability ($\beta$) | 0.08 |
| Infection duration | 7 days |
| Mortality probability | 0.01 |
| Initially infected individuals | 10 |
| Vaccination fraction | 0 |
| Mask multiplier | 1 |
| Lockdown multiplier | 0.3 |
| Lockdown activation threshold | 0.02 |
| Lockdown deactivation threshold | 0.005 |
| Random seed | 42 |

The random seed is used to make the simulation reproducible. Running the simulation again with the same seed and configuration allows us to reproduce the same random outcomes.

**Configuration note:** The 200-day value is the default simulation limit. Some experiments may use an explicitly overridden limit. In particular, the Epidemiological Analysis baseline reports an average of 1,322 simulated days, so it cannot be described as a run using the 200-day default. The exact override used for the Epidemiological Analysis runs should be taken from the experiment command or configuration file; the average number of days completed is not itself the configured maximum.


## 3. Sequential Simulation
### 3.1 Overview
In Sequential Simulation, we developed the basic version of the pandemic simulation using a single thread.


The main purpose of this part was to make sure that the simulation works correctly before improving it with parallel programming.


The program initializes the population, updates the health status of individuals every day and stores the daily results in a CSV file.


### 3.2 Code Structure
The implementation is divided into different files, with each file handling a specific responsibility.

| File | Purpose |
|---|---|
| `Grid.h / Grid.cpp` | Stores the population grid and provides access to individual cells. |
| `Random.h / Random.cpp` | Generates deterministic random values. |
| `Simulation.h / Simulation.cpp` | Handles population initialization and daily simulation updates. |
| `CSVWriter.h / CSVWriter.cpp` | Writes daily simulation results into a CSV file. |
| `CLI.h / CLI.cpp` | Reads and processes command-line arguments. |
| `main.cpp` | Controls the overall execution of the simulation. |

This structure keeps the code organized and makes it easier to maintain and extend in later parts.


### 3.3 Population Initialization
At the beginning of the simulation, a square grid of size $N \times N$ is created. Each cell represents one individual in the population.


Initially, all individuals are susceptible. The program then uses the configured vaccination fraction to select individuals who will start in the Vaccinated state. After vaccination, the required number of susceptible individuals are selected and marked as Infected.


The selection process uses a deterministic shuffle based on the configured random seed. This makes the initial population distribution reproducible when the same seed and configuration are used.


### 3.4 Daily Disease Progression
The simulation updates the health status of every individual once per day. Each individual can be in one of five states:


- **Susceptible (S):** Can become infected through contact with infected neighbours.

- **Infected (I):** Currently carrying the infection.

- **Recovered (R):** Has completed the infection period and recovered.

- **Vaccinated (V):** Protected through initial vaccination.

- **Dead (D):** Has died after the infection period.


For every susceptible individual, the program checks the eight surrounding cells (including diagonal neighbours). Neighbours outside the grid are ignored.


If the number of infected neighbours is $k$, the infection probability is calculated as:


```math

P(\text{infection}) = 1-(1-\beta_{\text{effective}})^k

```


Here, $\beta_{\text{effective}}$ represents the effective infection probability after considering the configured mask and lockdown factors.


A deterministic random value is generated for each cell and day. The individual becomes infected if this value is smaller than the calculated infection probability.


An infected individual remains infected until the configured infection duration is reached. After that, a separate deterministic random value is used to decide whether the individual dies or recovers.


The mortality decision uses a separate random-number stream from the infection decision. This keeps the two random decisions independent within the deterministic random-number generation scheme.


### 3.5 Double Buffering
The sequential simulation uses two grids:


- `currentGrid`: stores the population state at the beginning of the day.

- `nextGrid`: stores the updated population state.


During a daily update, the program reads individual states only from `currentGrid` and writes the calculated states into `nextGrid`.


After every cell has been processed, the two grids are swapped using `std::swap()`.


This technique is called **double buffering**. It ensures that the result for one individual does not affect the calculation of another individual during the same simulation day. Every update is therefore based on the same previous-day population state.


### 3.6 Lockdown and Effective Infection Probability
The simulation supports both mask and lockdown effects.


The effective infection probability is initially calculated as:


```math

\beta_{\text{effective}} = \beta \times \text{maskMultiplier}

```


When lockdown is active, it is further modified:


```math

\beta_{\text{effective}} =

\beta \times \text{maskMultiplier}

\times \text{lockdownMultiplier}

```


The lockdown mechanism uses two thresholds:


- Lockdown is activated when the infected population fraction becomes greater than the lockdown-on threshold.

- Lockdown is deactivated when the infected population fraction becomes smaller than the lockdown-off threshold.


Using separate activation and deactivation thresholds helps prevent frequent switching when the infection level is close to a single threshold.


### 3.7 CSV Output and Reproducibility
The `CSVWriter` class stores the simulation results in a CSV file.


At the beginning of the file, the program writes the following columns:

| Column | Description |
|---|---|
| `day` | Simulation day |
| `S` | Number of susceptible individuals |
| `I` | Number of infected individuals |
| `R` | Number of recovered individuals |
| `V` | Number of vaccinated individuals |
| `D` | Number of dead individuals |
| `beta_eff` | Effective infection probability |
| `checksum` | Checksum of the population grid |

A row is written for the initial population (day 0) and after each simulated day.


The checksum is calculated using the health state and infection-day counter of every cell. It helps compare simulation states and check whether different implementations produce matching results.


The program also checks whether the output file opens successfully and whether writing a row fails. Errors are reported through exceptions.


### 3.8 Command-Line Configuration
The simulation accepts command-line arguments to configure important parameters, including:


- Grid size and maximum number of days.

- Random seed and initial infected population.

- Infection probability and infection duration.

- Mortality and vaccination probabilities.

- Mask and lockdown multipliers.

- Lockdown activation and deactivation thresholds.

- Output CSV filename.


The command-line interface validates the supplied arguments and reports errors for invalid values, missing arguments, or unknown options. This allows experiments to be performed with different configurations without changing the source code.


### 3.9 Sequential Simulation Summary
Sequential Simulation provides the sequential reference implementation of the pandemic simulation. It establishes the basic population model, disease progression rules, deterministic random-number generation, double-buffered updates, and CSV-based result recording.


This implementation serves as the baseline for comparing the parallel and asynchronous versions developed in the later development stages.


## 4. Parallel Execution
### 4.1 Overview
In Sequential Simulation, the simulation processed the entire grid using a single thread. This means that only one part of the grid was updated at a time.


In Parallel Execution, we extended the implementation to use multiple threads so that different parts of the grid could be processed simultaneously.


The main idea is to divide the grid into smaller portions and assign these portions to different threads. This allows multiple cells to be updated at the same time and can reduce the overall execution time.


However, parallel execution also introduces challenges such as thread creation overhead, synchronization and correct handling of shared data.


### 4.2 Why Parallelism Is Possible
Our simulation uses double buffering, which makes parallel execution easier.


Each thread reads the same current grid but updates only its assigned portion of the next grid.


Since different threads write to different cells, they do not need to modify the same cell simultaneously.


After all threads finish their assigned work, the main thread waits for them to complete. Only then are the current and next grids swapped.


This ensures that the simulation does not move to the next day before all updates for the current day are finished.


### 4.3 Thread-Per-Day Approach
In the thread-per-day approach, new threads are created to process the grid during each simulation day.


The grid is divided into smaller portions, and each thread receives a portion to process.


Once all threads complete their work, the main thread waits for them and then continues with the next simulation day.


**Limitation:** Creating and joining threads repeatedly introduces overhead. For smaller workloads, this overhead can become significant compared with the actual computation.


### 4.4 Thread Pool Approach
To reduce repeated thread creation, we also used a thread pool.


A thread pool creates a fixed group of worker threads that can be reused for different tasks.


Instead of creating new threads for every portion of the grid, the program submits tasks to the pool. Available worker threads pick up these tasks and execute them.


The main benefits are:


- Worker threads can be reused.

- Repeated thread creation is avoided.

- Multiple grid portions can be processed concurrently.

- Task scheduling becomes easier to manage.


The thread pool is especially useful when the simulation has many smaller tasks.


### 4.5 Methods of Dividing the Grid
We considered three methods for distributing the grid among threads.


#### A. Row Strips
In this method, the grid is divided into horizontal sections.


Each thread receives a group of consecutive rows to process.


For example, if a grid has 100 rows and four threads are used, each thread can process approximately 25 rows.


This method is simple and provides continuous memory access because nearby cells are stored close to each other.


#### B. Square Blocks
In this method, the grid is divided into smaller rectangular or square blocks.


Each thread is assigned one or more blocks instead of complete rows.


This provides another way to distribute work across the grid and can be useful when the grid is divided into smaller tasks.


#### C. Interleaved Rows
In this method, rows are distributed among threads in an alternating manner.


For example, with four threads:


- Thread 1 processes rows 0, 4, 8, ...

- Thread 2 processes rows 1, 5, 9, ...

- Thread 3 processes rows 2, 6, 10, ...

- Thread 4 processes rows 3, 7, 11, ...


This distributes rows across the threads rather than assigning consecutive groups.


Each method has different memory-access and scheduling characteristics, which can affect performance.


### 4.6 Thread Count Experiments
We tested different thread counts to understand how the number of workers affects execution time.


The experiments evaluate the following thread counts:


```math

T = 1, 2, 3, 4, 7, 8, 16

```


The purpose is to compare the sequential execution time with parallel execution and observe how performance changes as more threads are used.

The strong-scaling experiment in Performance Benchmarking uses a separate set of thread counts (1, 2, 4, 8, 14 and 28), as reported in Section 6.3. These values should not be confused with the thread-count set listed here for the Parallel Execution experiments.

Adding more threads does not always guarantee faster execution because thread management, synchronization and memory access also require time.


### 4.7 Correctness Comparison
Performance is useful only when the parallel implementation produces correct results.


For this reason, the parallel simulation results need to be compared with the sequential implementation.


The comparison uses the daily CSV output, including:


- Susceptible population.

- Infected population.

- Recovered population.

- Vaccinated population.

- Deceased population.

- Effective infection probability.

- Grid checksum.


Matching daily population counts and checksums provide evidence that the parallel implementation follows the same simulation behaviour as the sequential baseline for the tested configuration.


The checksum is particularly useful because it helps detect differences in the underlying grid state, even when the total population counts happen to match.


### 4.8 Parallel Execution Conclusion
Parallel Execution extends the sequential simulation by introducing multiple threads and different ways of distributing grid work.


We explored both thread-per-day execution and a reusable thread pool. We also considered row strips, square blocks and interleaved rows as different ways of dividing the grid.


The main learning from this part is that parallel performance depends not only on the number of threads but also on how work is divided and scheduled. Correct synchronization and validation are equally important.


## 5. Asynchronous Processing
### 5.1 Overview
In Asynchronous Processing, we extended the simulation to handle some tasks in the background instead of making the main simulation wait for them.


We focused on two main features:


1. **Asynchronous Snapshot Writing:** Saving the simulation grid while allowing the simulation to continue its work.

2. **Asynchronous Parameter Sweep:** Running multiple simulation configurations without waiting for each one to finish before starting the next.


These features help us understand how asynchronous programming can improve resource utilization and reduce unnecessary waiting.


### 5.2 Snapshot Writing
A snapshot is a saved copy of the simulation grid at a particular point in time.


Snapshots are useful because they allow us to examine how the population looked on a specific simulation day.


There are two approaches to saving snapshots.


#### A. Blocking Snapshot Writing
In blocking snapshot writing, the simulation waits until the snapshot has been written successfully before continuing.


The process is simple:


1. The simulation reaches the required snapshot day.

2. The current grid is written to a file.

3. The writing operation completes.

4. The simulation continues with the next day.


The main disadvantage is that the simulation remains idle while the file is being written.


If snapshots are large or writing takes more time, this can increase the total execution time.


#### B. Asynchronous Snapshot Writing
In asynchronous snapshot writing, a separate worker handles the file-writing operation.


The simulation can continue processing other days while the snapshot is being written in the background.


However, we must ensure that the data being written does not change while the worker is accessing it.


For this reason, the snapshot data is copied before it is passed to the background writer.


The process is:


1. The simulation reaches the snapshot day.

2. A copy of the current grid is prepared.

3. The snapshot-writing task is submitted to the background worker.

4. The simulation continues its execution.

5. The worker writes the saved copy to the output file.

6. Pending writing tasks are handled before the program exits.


This approach reduces the time the main simulation spends waiting for file operations.


### 5.3 Why Do We Need to Copy the Grid?
Copying the grid is important for maintaining correct snapshot data.


Suppose we directly pass the simulation's current grid to a background writer. The simulation may continue updating its grid while the writer is still accessing it.


In that situation, the writer could read data while it is changing, resulting in an inconsistent snapshot.


By creating a separate copy, the background worker receives a stable version of the grid.


The simulation can then continue updating its own data without affecting the snapshot being written.


The main trade-off is additional memory usage because a separate copy of the grid must be maintained.


### 5.4 Controlling Pending Snapshot Tasks
Asynchronous operations need proper management because background tasks may take longer to finish.


We use a queue limit, represented by $Q$, to control the maximum number of pending snapshot-writing tasks.


The queue limit helps prevent too many snapshot tasks from accumulating in memory.


The implementation also supports an artificial I/O delay through the `--io-latency` parameter. This helps us study how the system behaves when writing takes additional time.


At the end of the simulation, pending snapshot tasks must be completed, and writing failures must be reported.


### 5.5 Asynchronous Parameter Sweep
A parameter sweep means running the same simulation with different parameter values.


For example, we may want to study how the disease behaves when the infection probability or vaccination fraction changes.


Instead of running every configuration manually, we use a parameter-sweep component to manage multiple simulation runs.


Each run can use a different combination of parameters, such as:


- Infection probability ($\beta$).

- Vaccination fraction ($v$).

- Random seed.


The results of each run are summarized using the following measurements:

| Metric | Meaning |
|---|---|
| Peak infected fraction | Highest fraction of the population infected during the run. |
| Peak day | Day on which the infected population reaches its maximum. |
| Total infected | Total number of individuals who experienced infection. |
| Total deaths | Number of individuals who died. |
| Days simulated | Number of days required by the run. |

These measurements help us compare different epidemic scenarios.


### 5.6 Completion Order and Time Limits
When multiple simulations run asynchronously, they may finish at different times.


The order in which runs finish does not necessarily match the order in which they were submitted.


Reporting results as soon as each run finishes can make the experiment more responsive because we do not need to wait for a slower run before displaying completed results.


A configurable time limit is also supported for parameter sweeps.


When the time limit is reached:


- Tasks that have not started should be cancelled.

- Tasks that are already running should be allowed to finish.

- Results from completed tasks should be retained.

- Missing or unfinished runs should be reported.


This helps prevent the program from treating incomplete experiments as successful results.


### 5.7 Asynchronous Processing Conclusion
Asynchronous Processing introduced asynchronous operations into the simulation.


Asynchronous snapshot writing allows file operations to happen in the background, reducing unnecessary waiting in the main simulation. Copying the grid ensures that saved snapshots remain consistent even when the simulation continues running.


The parameter-sweep component makes it easier to run and compare different epidemic configurations. It also introduces important considerations such as task completion order, queue limits and handling incomplete runs.


Overall, this module demonstrates how asynchronous programming can improve the organization and execution of longer simulation workloads.


## 6. Performance Benchmarking
### 6.1 Overview
In Performance Benchmarking, we focused on measuring the performance of our simulation under different conditions.


The main purpose was to understand how execution time changes when we increase the number of threads, change the way work is divided or run multiple simulations at the same time.


We also studied the effect of snapshot writing on overall execution time.


For a fair comparison, the experiments used repeated measurements. We used the median execution time to compare different configurations.


### 6.2 Performance Metrics
We used the following metrics to understand the performance of the simulation.


**1. Speedup**


Speedup tells us how much faster a parallel program runs compared with its sequential version.


```math

S(p)=\frac{T_1}{T_p}

```


Here, $T_1$ is the execution time using one thread and $T_p$ is the execution time using $p$ threads.


**2. Parallel Efficiency**


Efficiency tells us how effectively the available threads are being used.


```math

E(p)=\frac{S(p)}{p}

```


A higher efficiency means that the threads are being used more effectively.


**3. Amdahl's Law**


Amdahl's law explains that the speedup of a program is limited by the portion of work that cannot be parallelized.


```math

S(p)=\frac{1}{f+\frac{1-f}{p}}

```


Here, $f$ represents the serial fraction of the program.


**4. Gustafson's Law**


Gustafson's law explains how speedup can improve when the problem size increases with the number of processors.


```math

S(p)=p-f(p-1)

```


**5. Karp–Flatt Metric**


The Karp–Flatt metric helps estimate the effective serial portion of a program from its measured speedup.


```math

e=\frac{1/S-1/p}{1-1/p}

```


These formulas help us understand not only how much faster the program becomes, but also how efficiently the available processing resources are being used.


### 6.3 D1 — Strong Scaling
In strong scaling, the problem size remains fixed while the number of threads increases.


The objective is to check how much faster the same workload can be completed using additional threads.


**Experimental results:**

| Threads | Median time (seconds) | Speedup | Efficiency |
|---:|---:|---:|---:|
| 1 | 61.284 | 1.00× | 100.0% |
| 2 | 33.782 | 1.81× | 90.7% |
| 4 | 21.201 | 2.89× | 72.3% |
| 8 | 16.320 | 3.76× | 47.0% |
| 14 | 14.515 | 4.22× | 30.2% |
| 28 | 14.491 | 4.23× | 15.1% |

**Observations:**


- Increasing the number of threads reduces execution time.

- The improvement is quite good when moving from 1 to 8 threads.

- At 14 threads, the speedup reaches approximately 4.22×.

- Increasing the thread count from 14 to 28 provides almost no additional improvement.

- Parallel efficiency decreases as more threads are added.


This shows that adding more threads does not always result in better performance. After a certain point, overhead and hardware limitations reduce the benefit of additional threads.


### 6.4 D2 — Weak Scaling
In weak scaling, the problem size increases along with the number of threads.


The aim is to keep the amount of work assigned to each thread approximately constant.


In our experiment, each thread was assigned approximately one million cells.


**Experimental results:**

| Threads | Grid size | Total cells | Cells per thread | Median time (seconds) |
|---:|---:|---:|---:|---:|
| 1 | 1000 × 1000 | 1,000,000 | 1,000,000 | 3.884 |
| 2 | 1414 × 1414 | 1,999,396 | 999,698 | 4.146 |
| 4 | 2000 × 2000 | 4,000,000 | 1,000,000 | 4.994 |
| 8 | 2828 × 2828 | 7,997,584 | 999,698 | 7.241 |
| 14 | 3742 × 3742 | 14,002,564 | 1,000,183 | 11.603 |

**Observations:**


- The work per thread remains approximately constant.

- However, total execution time increases as the problem size grows.

- The execution time increases from 3.884 seconds with one thread to 11.603 seconds with 14 threads.

- This suggests that memory usage, cache behaviour and other overheads affect performance as the grid becomes larger.


Therefore, the simulation does not achieve ideal weak scaling in these experiments.


### 6.5 D3 — Effect of Chunk Size
In this experiment, we studied how dividing the grid into different numbers of chunks affects execution time.


A chunk represents a portion of the grid that can be assigned as a separate task.


We used 14 threads and tested different chunk counts.


**Experimental results:**

| Number of chunks | Median time (seconds) |
|---:|---:|
| 14 | 0.897428 |
| 28 | 0.841128 |
| 56 | 0.818742 |
| 112 | 0.785456 |
| 224 | 0.803074 |
| 448 | 0.818034 |
| 896 | 0.873550 |

**Observations:**


- Increasing the number of chunks initially improves performance.

- The lowest measured time was obtained with 112 chunks.

- Beyond 112 chunks, execution time starts increasing.

- Too few chunks may not distribute work effectively.

- Too many chunks can introduce additional scheduling overhead.


Based on the tested configurations, 112 chunks gave the best result.


### 6.6 D3 — Comparison of Grid Division Methods
We also compared three ways of distributing grid work among 14 threads using 112 chunks.

| Division method | Median time (seconds) |
|---|---:|
| Row strips | 0.795094 |
| Square blocks | 0.795915 |
| Interleaved rows | 0.824134 |

**Observations:**


Row strips and square blocks produced almost identical results. Interleaved rows took slightly more time in this experiment.


This shows that the way data is distributed can affect performance, even when the total amount of work remains the same.


### 6.7 D3 — Sequential vs Parallel Execution
The next experiment compares sequential execution, thread-per-day execution and thread-pool execution for different grid sizes.


The main purpose is to understand when parallel execution becomes more useful than sequential execution.


**Experimental results:**

| Grid size | Sequential (s) | Thread-per-day (s) | Thread pool (s) |
|---:|---:|---:|---:|
| 50 | 0.009152 | 0.074574 | 0.029402 |
| 100 | 0.037889 | 0.111887 | 0.031635 |
| 200 | 0.145867 | 0.110350 | 0.072237 |
| 300 | 0.316889 | 0.158900 | 0.114171 |
| 500 | 0.878485 | 0.297541 | 0.235430 |
| 750 | 2.074610 | 0.557698 | 0.498275 |
| 1000 | 3.687108 | 0.951424 | 0.890681 |

**Observations:**


- For very small grids, sequential execution is faster because parallel execution introduces additional overhead.

- As the grid size increases, parallel execution becomes more beneficial.

- The thread pool performs better than thread-per-day execution in all the tested configurations.

- For larger grids, the time saved through parallel execution becomes much more noticeable.


This experiment shows that parallel programming is most useful when the workload is large enough to justify the overhead.


### 6.8 D4 — Independent Simulation Throughput
In this experiment, we studied how to distribute the available threads across multiple independent simulation runs.


Instead of focusing on completing one simulation as quickly as possible, the objective was to complete as many independent simulations as possible in a given amount of time.


**Experimental results:**

| Concurrent runs | Threads per run | Median total time (seconds) | Throughput (runs/second) |
|---:|---:|---:|---:|
| 1 | 14 | 75.575 | 0.4234 |
| 2 | 7 | 47.500 | 0.6737 |
| 7 | 2 | 30.342 | 1.0547 |
| 14 | 1 | 28.318 | 1.1300 |

**Observations:**


- Running more independent simulations at the same time improves overall throughput in these experiments.

- The highest throughput was achieved with 14 concurrent runs, using one thread per run.
- Assigning all 14 threads to one simulation was less effective when the objective was to complete multiple independent runs.

The reported throughput values correspond to 32 completed simulation runs per configuration (for example, 32 / 75.575 = 0.4234 runs/second). Throughput is calculated as:

```math
\text{Throughput} = \frac{\text{Number of completed runs}}{\text{Total elapsed time}}
```

The 32-run count should match the experiment logs; retain this value only if the logs confirm that all 32 runs completed in each configuration.

This shows that the best resource allocation depends on the objective. If we want to finish one large simulation quickly, we may use more threads for that run. If we want to complete many independent simulations, distributing resources across runs may be better.


### 6.9 D5 — Effect of Snapshot Writing
In this experiment, we studied how saving snapshots affects the total simulation time.


We compared three situations:


1. No snapshot writing.

2. Blocking snapshot writing.

3. Asynchronous snapshot writing.


We also changed the simulated I/O latency, snapshot interval and asynchronous queue limit.


**Selected experimental results:**

| Mode | I/O latency | Snapshot interval | Queue limit | Median time (seconds) |
|---|---:|---:|---:|---:|
| No snapshots | 0 ms | — | — | 4.49 |
| Blocking | 0 ms | 10 | — | 5.89 |
| Blocking | 100 ms | 10 | — | 7.99 |
| Blocking | 250 ms | 10 | — | 10.96 |
| Asynchronous | 0 ms | 10 | 1 | 4.67 |
| Asynchronous | 0 ms | 10 | 2 | 4.65 |
| Asynchronous | 0 ms | 10 | 4 | 4.71 |
| Asynchronous | 100 ms | 10 | 1 | 4.85 |
| Asynchronous | 100 ms | 10 | 2 | 4.92 |
| Asynchronous | 100 ms | 10 | 4 | 4.97 |
| Asynchronous | 250 ms | 10 | 1 | 6.60 |
| Asynchronous | 250 ms | 10 | 2 | 5.71 |
| Asynchronous | 250 ms | 10 | 4 | 5.56 |

**Observations:**


- Without snapshots, the simulation takes the least time.

- Blocking snapshot writing increases execution time because the simulation has to wait for writing to finish.

- Increasing I/O latency makes blocking snapshot writing more expensive.

- Asynchronous writing reduces the waiting time by allowing simulation and file writing to overlap.

- At 250 ms latency and an interval of 10, increasing the queue limit from 1 to 4 reduces the measured time from 6.60 to 5.56 seconds.

- Queue size does not always improve performance, because its effect depends on the workload and writing delay.


Overall, asynchronous snapshot writing is useful when saving snapshots would otherwise make the simulation wait for a long time.


### 6.10 Performance Benchmarking Conclusion
Performance Benchmarking helped us understand that simulation performance depends on several factors, not just the number of threads.


Strong scaling showed that adding threads improves execution time up to a point, after which the benefit becomes smaller. Weak scaling showed that increasing the problem size can increase execution time even when the work per thread remains approximately constant.


We also found that chunk size and work distribution affect scheduling performance. The thread pool performed better than thread-per-day execution in the tested grid sizes, while independent-run experiments achieved the highest throughput with 14 concurrent single-threaded runs.


Finally, asynchronous snapshot writing reduced the impact of I/O delays compared with blocking writing.


These experiments show why it is important to select the right parallel strategy according to the size and type of workload.


## 7. Epidemiological Analysis
### 7.1 Overview
In Epidemiological Analysis, we studied how different parameters affect the spread of the disease.


The main objective was to understand how infection probability, vaccination, masks and lockdown measures change the behaviour of an epidemic.


To make the results more reliable, we performed experiments using multiple random seeds. We then calculated the average values and standard deviations of the main epidemic measurements.


The main measurements used were:


- **Peak infected fraction:** The highest fraction of the population infected at the same time.

- **Peak day:** The day on which the infected population reached its maximum.

- **Total infected:** The total number of people who were infected during the simulation.

- **Total deaths:** The total number of deaths recorded.

- **Days simulated:** The number of days required for the simulation to finish.


### 7.2 E1 — Baseline Epidemic Behaviour
First, we studied the epidemic using the baseline parameter values, with an extended simulation limit for this experiment.


We ran the simulation with 10 different random seeds to observe how the results change with different initial random conditions.


**Average results:**

| Measurement | Mean | Standard deviation |
|---|---:|---:|
| Peak infected fraction | 1.20% | 0.12% |
| Peak day | 319.10 | 68.32 |
| Total infected | 989,053.60 | 80.01 |
| Total deaths | 9,864.30 | 166.71 |
| Days simulated | 1,322 | 256.87 |

The average number of simulated days is greater than the 200-day default limit listed in Section 2.7. Therefore, this experiment used an extended simulation limit. The exact configured maximum-day value is not stated in the available experiment record. It must be recovered from the E1 command or configuration file before submission; it should not be inferred from the average of 1,322 days.

**Observations:**


- All 10 simulation runs reached completion.

- The average peak infected fraction was approximately 1.20%.

- The peak day varied between different random seeds.

- The total number of infected people and deaths remained relatively close across the runs.


This experiment gives us a baseline for comparing the effects of other parameters.


### 7.3 E2 — Effect of Infection Probability
In this experiment, we changed the infection probability $\beta$ while keeping the other parameters fixed.


The purpose was to understand how the infection probability affects the speed and overall size of an epidemic.


**Experimental results:**

| Infection probability ($\beta$) | Peak infected fraction | Total infected | Total deaths | Completed runs |
|---:|---:|---:|---:|---:|
| 0.02 | 0.0088% | 52.11 | 0.56 | 9/9 |
| 0.03 | 0.0160% | 259.22 | 2.22 | 9/9 |
| 0.04 | 0.1814% | 64,097.00 | 651.20 | 4/10 |
| 0.05 | 1.3722% | 224,058.56 | 2,233.44 | 9/9 |
| 0.06 | 1.8859% | 237,772.11 | 2,375.67 | 9/9 |
| 0.08 | 2.0956% | 234,637.22 | 2,335.00 | 9/9 |

**Observations:**


- At lower infection probabilities, the epidemic remained relatively small.

- Increasing $\beta$ generally increased the peak infected fraction and the number of infected people.

- The results show a clear difference between the lower infection probabilities and the higher values.

- For $\beta=0.04$, only 4 out of 10 runs completed. Therefore, its reported averages are based only on completed runs and may be biased; they should not be compared directly with the fully completed groups as if all 10 runs had finished.


The experiment shows that infection probability has a major effect on epidemic behaviour. Even a change in this parameter can lead to a considerably different outcome.


### 7.4 E3 — Effect of Vaccination
In this experiment, we changed the vaccination fraction while keeping the other parameters fixed.


The purpose was to understand whether increasing vaccination reduces the spread of infection.


**Experimental results:**

| Vaccination fraction | Peak infected fraction | Total infected | Total deaths | Completed runs |
|---:|---:|---:|---:|---:|
| 0.20 | 1.5191% | 189,177.44 | 1,882.44 | 9/9 |
| 0.30 | 0.6009% | 138,263.50 | 1,376.70 | 10/10 |
| 0.40 | 0.0402% | 1,602.11 | 18.11 | 9/9 |
| 0.50 | 0.0173% | 179.00 | 2.11 | 9/9 |
| 0.60 | 0.0127% | 89.67 | 0.89 | 9/9 |
| 0.70 | 0.0100% | 40.11 | 0.22 | 9/9 |

**Observations:**


- Increasing vaccination generally reduced the peak infected fraction.

- The total number of infected people also decreased as vaccination increased.

- At 40% vaccination, the average number of infected people was already much lower than at 20% vaccination.

- At 70% vaccination, the average total infected population was approximately 40 people.


These results show that vaccination can significantly reduce the spread of infection in the simulation.


However, the exact effect depends on the model parameters and the random seed. The results should be understood as outcomes of this simulation rather than a direct estimate for a real population.


### 7.5 E4 — Effect of Masks and Lockdown
In this experiment, we compared different intervention settings to understand their effect on epidemic spread.


We considered the following configurations:


- **Baseline:** No additional intervention.

- **Masks:** Mask-related reduction in effective infection probability.

- **Lockdown:** Infection probability is reduced when the lockdown condition is activated.

- **Combined:** Both mask and lockdown settings are applied.


**Experimental results:**

| Configuration | Peak infected fraction | Total infected | Total deaths | Completed runs |
|---|---:|---:|---:|---:|
| Baseline | 2.6017% | 247,209.78 | 2,438.67 | 9/9 |
| Masks | 1.2690% | 218,467.00 | 2,193.22 | 9/9 |
| Lockdown | 2.0956% | 234,637.22 | 2,335.00 | 9/9 |
| Combined | 1.2690% | 218,467.00 | 2,193.22 | 9/9 |

**Observations:**


- The baseline configuration had the highest peak infected fraction.

- The masks configuration showed a lower peak infected fraction compared with the baseline.

- Lockdown also reduced the peak infected fraction, although the reduction was smaller in this experiment.

- The combined configuration produced the same recorded summary values as the masks configuration.


The identical results for masks and combined configurations should be interpreted carefully. They may indicate that the additional lockdown setting did not change the recorded outcome in these runs. This should be checked against the configuration and output files before drawing a stronger conclusion.


Overall, the experiment shows that intervention settings can change epidemic behaviour, but their effects should be evaluated using the actual simulation outputs.


### 7.6 E5 — Comparison with the Standard SIRD Model
In this experiment, we compared our grid-based simulation with the standard SIRD model.


The main difference between the two models is how they represent the population.


- **Grid-based model:** Each individual is represented by a cell in a two-dimensional grid. Infection spreads through the eight neighbouring cells.

- **SIRD model:** The population is treated as a well-mixed group. Infection spreads based on the overall number of susceptible and infected individuals rather than their physical positions.


For the comparison, we studied the infection peak, the day on which the peak occurred and the final number of deaths.


**Experimental results:**

| Measurement | Grid-based model | Standard SIRD model |
|---|---:|---:|
| Peak infected population | 11,580 | 442,050 |
| Day of peak infection | 346 | 26 |
| Final infected population | 0 | 1 |
| Total deaths | 9,864 | 9,880 |
| Days simulated | 1,715 | 131 |

**Observations:**


- The SIRD model reached its infection peak much earlier, on day 26, compared with day 346 in the grid-based model.

- The peak infected population was much higher in the SIRD model.

- The grid-based model showed a slower spread because infection could only move through neighbouring cells.

- The total number of deaths was quite similar in both models, even though their infection curves were very different.

- Both simulations eventually reached a state where almost no infected individuals remained.


**Why are the results different?**


The standard SIRD model assumes that the population is well mixed. This means that infected individuals can potentially spread the disease throughout the population without considering physical distance.


In our grid-based model, infection depends on the local neighbourhood of each cell. Therefore, the disease spreads through nearby cells rather than affecting the entire population at once.


This creates a slower and more localized pattern of infection. It also explains why the grid-based model has a later and smaller infection peak.


The comparison shows that the assumptions used in an epidemic model can strongly affect its predicted behaviour.


### 7.7 Epidemiological Analysis Conclusion
Epidemiological Analysis helped us understand how different parameters affect the spread of an epidemic.

The baseline experiment showed that results can vary across random seeds. The infection probability experiment demonstrated that higher infection probability can lead to a larger outbreak. The vaccination experiment showed a strong reduction in infections as vaccination coverage increased.

The intervention experiment also showed that masks and lockdown settings can reduce the peak infected fraction compared with the baseline configuration. The comparison with the SIRD model further demonstrated how spatial structure changes the speed and pattern of disease transmission.

These experiments demonstrate that simulation parameters play an important role in epidemic behaviour. Running multiple seeds and comparing averages helps us understand overall trends rather than relying on a single simulation run.

## 8. Experimental Environment and Reproducibility
### 8.1 Hardware Environment
All experiments were performed in a WSL environment on a system with the following hardware configuration.

| Component | Configuration |
|---|---|
| Processor | Intel Core Ultra 5 225H |
| CPUs visible to WSL | 14 |
| Cores reported by WSL | 14 |
| Threads per core reported by WSL | 1 |
| Available RAM visible to WSL | Approximately 7.5 GiB |
| L1 Data Cache | 672 KB |
| L1 Instruction Cache | 896 KB |
| L2 Cache | 42 MB |
| L3 Cache | 18 MB |

The CPU and cache information was collected using system information commands inside WSL. The reported CPU configuration describes what was visible to the WSL environment during testing.


### 8.2 Software Environment
The following software tools and versions were used.

| Software | Version / Environment |
|---|---|
| Operating System | Ubuntu 26.04 LTS (WSL) |
| Programming Language | C++ |
| C++ Standard | C++17 |
| Compiler | GCC 15.2.0 |
| Build System | CMake 4.2.3 |
| Execution Environment | Windows Subsystem for Linux (WSL) |

CMake was used to configure the project and build the executable files. GCC was used to compile the C++ source code.


### 8.3 Performance Measurement Methodology
We followed a consistent approach while performing the performance experiments.


- Different thread counts and workload configurations were tested.

- Performance experiments were repeated to reduce the effect of temporary system variations.

- The median execution time was used when comparing repeated performance measurements.

- The simulation execution time was used for performance comparisons, while snapshot experiments also considered the effect of file-writing operations.

- Different grid sizes, chunk counts, thread configurations and I/O delays were tested.

- CSV files were generated to store the experimental measurements for later analysis.


Using repeated measurements and median values helps reduce the influence of unusually high or low execution times.


### 8.4 Reproducibility
We used a deterministic random number generation approach based on the seed, simulation day, cell index and random stream.


This makes it possible to reproduce simulation results when the same configuration and seed are used.


The experiments also generated CSV files containing simulation results and performance measurements. These files can be used to verify the results and generate graphs.


The project uses separate Git branches to organize its main modules:

| Branch | Main purpose |
|---|---|
| main | Sequential simulation |
| feature/parallel-execution | Parallel execution |
| feature/asynchronous-processing | Asynchronous processing |
| analysis/performance-benchmarking | Performance benchmarking |
| analysis/epidemiological-modelling | Epidemiological analysis |

Maintaining separate development branches makes implementation changes easier to track and supports independent development and evaluation of each module.


### 8.5 Limitations
Some limitations should be considered while interpreting the results.


- Performance measurements depend on the available hardware and system load.

- WSL may not expose the complete physical hardware configuration directly.

- The simulation uses a simplified epidemic model and does not represent every factor involved in real-world disease transmission.

- Results from a limited number of random seeds may not represent every possible simulation outcome.

- Some parameter combinations may require a longer execution time to reach the end of the epidemic.


Despite these limitations, the experiments provide a useful way to study parallel performance and understand how different epidemic parameters affect simulation results.


## 9. Conclusion and Future Improvements
### 9.1 Overall Conclusion
In this project, we developed a grid-based epidemic simulation and gradually extended it from a sequential implementation to parallel execution and asynchronous operations.


In Sequential Simulation, we implemented the basic simulation using a two-dimensional grid. Each cell represented an individual and could be in one of five states: Susceptible, Infected, Recovered, Vaccinated or Dead.


In Parallel Execution, we introduced multithreading to improve simulation performance. We explored different ways of dividing the grid and compared thread-per-day execution with a thread pool.


In Asynchronous Processing, we implemented asynchronous operations for snapshot writing and parameter sweeps. This helped us study how file-writing operations and independent simulation tasks can be handled without unnecessarily blocking the main simulation.


In Performance Benchmarking, we performed several performance experiments. We studied strong scaling, weak scaling, chunk sizes, work distribution, independent simulation throughput and snapshot-writing overhead.


Finally, in Epidemiological Analysis, we studied epidemic behaviour by changing infection probability, vaccination and intervention settings. We also compared our grid-based model with the standard SIRD model.


The experiments showed that parallel execution can significantly reduce simulation time, but the improvement depends on workload size, thread count and task distribution. We also observed that vaccination and other intervention settings can change the behaviour of an epidemic.


Overall, this project helped us understand both the practical implementation of parallel programming and the importance of experimental evaluation.


### 9.2 Future Improvements
There are several ways in which this project could be improved in the future.


1. **Improved memory management:** Large grids require considerable memory. More efficient data structures could help reduce memory usage.


2. **Better load balancing:** Dynamic work distribution could improve performance when different parts of the grid require different amounts of processing.


3. **More efficient snapshot storage:** Binary or compressed snapshot formats could reduce file size and writing time.


4. **Larger experimental studies:** Running more random seeds and testing additional parameter combinations could provide a better understanding of epidemic behaviour.


5. **More realistic epidemic models:** Additional factors such as population movement, age groups and different contact patterns could make the model more representative of real-world situations.


6. **Further performance optimization:** Additional profiling could help identify bottlenecks in memory access, thread scheduling and synchronization.


These improvements could make the simulation more efficient, scalable and useful for studying different epidemic scenarios.


### 9.3 Final Remarks
This project provided practical experience in sequential programming, multithreading, thread pools, asynchronous operations and performance analysis.


It also demonstrated that writing parallel code is not only about using more threads. Choosing the correct task division, managing synchronization and measuring performance are equally important.


The final project combines these concepts in a single simulation system and demonstrates how parallel computing can be applied to a computationally intensive problem.
