// Name: Arush Samanth
// Roll Number: MT26030
#ifndef SIMULATION_H
#define SIMULATION_H
#include "ThreadPool.h"
#include <memory>
#include <string>
#include "Grid.h"
#include <cstdint>

struct SimulationConfig {
    int gridSize = 1000;
    int maxDays = 200;
    int threadCount = 1;
    int chunkCount = 4;
    std::string division = "rows";
    std::string execution = "thread-per-day";
    double beta = 0.08;
    int infectionDuration = 7;
    double mortalityProbability = 0.01;

    int initialInfected = 10;
    double vaccinationFraction = 0.0;

    double maskMultiplier = 1.0;
    double lockdownMultiplier = 0.3;

    double lockdownOnThreshold = 0.02;
    double lockdownOffThreshold = 0.005;

    std::uint64_t seed = 42;

    // Part C: Snapshot configuration.
    int snapshotInterval = 0;
    bool asyncSnapshots = false;
    int maxPendingSnapshots = 2;
    int ioLatencyMs = 0;
};

struct PopulationCounts {
    std::uint64_t susceptible = 0;
    std::uint64_t infected = 0;
    std::uint64_t recovered = 0;
    std::uint64_t vaccinated = 0;
    std::uint64_t dead = 0;
};

class Simulation {
private:
    SimulationConfig config;
    Grid currentGrid;
    Grid nextGrid;
    std::unique_ptr<ThreadPool> threadPool;
    bool lockdownActive = false;

    void processRows(
        std::uint64_t day,
        double betaEffective,
        int startRow,
        int endRow
    );
    void processBlock(
    std::uint64_t day,
    double betaEffective,
    int startRow,
    int endRow,
    int startCol,
    int endCol
    );
public:
    explicit Simulation(const SimulationConfig& cfg);

    void initialize();

    // Return an independent copy for snapshot writing.
    Grid getGridSnapshot() const;

    PopulationCounts countPopulation() const;

    void simulateDay(std::uint64_t day);

    void simulateDayParallel(
        std::uint64_t day,
        int threadCount
    );

    void simulateDayParallelBlocks(
    std::uint64_t day,
    int threadCount
    );
    void simulateDayParallelInterleaved(
    std::uint64_t day,
    int threadCount
    );
    void simulateDayThreadPool(std::uint64_t day);
    bool hasInfections() const;

    double getEffectiveBeta() const;

    std::uint64_t calculateChecksum() const;
};

#endif