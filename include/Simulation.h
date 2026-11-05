// Name: Arush Samanth
// Roll Number: MT26030
#ifndef SIMULATION_H
#define SIMULATION_H

#include "Grid.h"

#include <cstdint>

struct SimulationConfig {
    int gridSize = 1000;
    int maxDays = 200;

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
    bool lockdownActive = false;
public:
    explicit Simulation(const SimulationConfig& cfg);

    void initialize();

    PopulationCounts countPopulation() const;

    void simulateDay(std::uint64_t day);

    bool hasInfections() const;

    double getEffectiveBeta() const;

    std::uint64_t calculateChecksum() const;
};

#endif