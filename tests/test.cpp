// Name: Arush Samanth
// Roll Number: MT26030
#include "Simulation.h"

#include <cassert>
#include <iostream>

int main() {

    // Test 1: Create a small 10 x 10 simulation.
    SimulationConfig config;
    config.gridSize = 10;
    config.maxDays = 10;
    config.initialInfected = 5;
    config.vaccinationFraction = 0.10;
    config.seed = 42;

    Simulation simulation(config);

    // Initialize the population.
    simulation.initialize();

    // Test 2: Check initial population counts.
    PopulationCounts counts = simulation.countPopulation();

    assert(counts.susceptible == 85);
    assert(counts.infected == 5);
    assert(counts.vaccinated == 10);
    assert(counts.recovered == 0);
    assert(counts.dead == 0);

    std::cout << "Test 1 passed: Initial population counts are correct."
              << std::endl;

    // Test 3: Check total population.
    std::uint64_t total =
        counts.susceptible +
        counts.infected +
        counts.recovered +
        counts.vaccinated +
        counts.dead;

    assert(total == 100);

    std::cout << "Test 2 passed: Total population is preserved."
              << std::endl;

    // Test 4: Simulate one day.
    simulation.simulateDay(1);

    counts = simulation.countPopulation();

    total =
        counts.susceptible +
        counts.infected +
        counts.recovered +
        counts.vaccinated +
        counts.dead;

    assert(total == 100);

    std::cout << "Test 3 passed: Simulation completed one day."
              << std::endl;

    std::cout << "\nAll basic tests passed!" << std::endl;

    return 0;
}