// Name: Arush Samanth
// Roll Number: MT26030
#include "Simulation.h"
#include "Random.h"
#include <cmath>
#include <stdexcept>
#include <vector>
#include <numeric>
#include <algorithm>

// Constructor
Simulation::Simulation(const SimulationConfig& cfg)
    : config(cfg),
      currentGrid(cfg.gridSize),
      nextGrid(cfg.gridSize) {

    if (config.maxDays < 0 ||
        config.infectionDuration <= 0 ||
        config.beta < 0.0 || config.beta > 1.0 ||
        config.mortalityProbability < 0.0 ||
        config.mortalityProbability > 1.0 ||
        config.vaccinationFraction < 0.0 ||
        config.vaccinationFraction > 1.0 ||
        config.maskMultiplier < 0.0 ||
        config.lockdownMultiplier < 0.0 ||
        config.lockdownMultiplier > 1.0 ||
        config.lockdownOffThreshold < 0.0 ||
        config.lockdownOnThreshold > 1.0 ||
        config.lockdownOffThreshold >= config.lockdownOnThreshold ||
        config.initialInfected < 0) {

        throw std::invalid_argument("Invalid simulation parameters");
    }

    const std::uint64_t population =
        static_cast<std::uint64_t>(config.gridSize) *
        static_cast<std::uint64_t>(config.gridSize);

    const std::uint64_t vaccinatedCount =
        static_cast<std::uint64_t>(
            config.vaccinationFraction * population
        );

    if (static_cast<std::uint64_t>(config.initialInfected) >
        population - vaccinatedCount) {

        throw std::invalid_argument(
            "Not enough susceptible individuals for initial infections"
        );
    }
}


// Initialize population
void Simulation::initialize() {

    const std::uint64_t population = currentGrid.totalCells();

    std::vector<std::uint64_t> indices(population);

    std::iota(indices.begin(), indices.end(), 0);

    // Deterministically shuffle population indices.
    for (std::uint64_t i = population; i > 1; --i) {

        const double randomValue =
            deterministicRandom(config.seed, 0, i - 1, 2);

        const std::uint64_t j =
            static_cast<std::uint64_t>(randomValue * i);

        std::swap(indices[i - 1], indices[j]);
    }

    // Vaccinate the required fraction.
    const std::uint64_t vaccinatedCount =
        static_cast<std::uint64_t>(
            config.vaccinationFraction * population
        );

    for (std::uint64_t i = 0; i < vaccinatedCount; ++i) {

        const std::uint64_t index = indices[i];

        int row = static_cast<int>(index / config.gridSize);
        int col = static_cast<int>(index % config.gridSize);

        currentGrid.at(row, col).state = State::Vaccinated;
    }

    // Infect initial susceptible individuals.
    std::uint64_t infectedCount = 0;

    for (std::uint64_t i = vaccinatedCount;
         i < population && infectedCount <
             static_cast<std::uint64_t>(config.initialInfected);
         ++i) {

        const std::uint64_t index = indices[i];

        int row = static_cast<int>(index / config.gridSize);
        int col = static_cast<int>(index % config.gridSize);

        currentGrid.at(row, col).state = State::Infected;
        currentGrid.at(row, col).infectionDays = 0;

        ++infectedCount;
    }
}


// Count population in each state
PopulationCounts Simulation::countPopulation() const {

    PopulationCounts counts;

    int n = currentGrid.getSize();

    for (int row = 0; row < n; ++row) {

        for (int col = 0; col < n; ++col) {

            State state = currentGrid.at(row, col).state;

            switch (state) {

                case State::Susceptible:
                    ++counts.susceptible;
                    break;

                case State::Infected:
                    ++counts.infected;
                    break;

                case State::Recovered:
                    ++counts.recovered;
                    break;

                case State::Vaccinated:
                    ++counts.vaccinated;
                    break;

                case State::Dead:
                    ++counts.dead;
                    break;
            }
        }
    }

    return counts;
}
void Simulation::simulateDay(std::uint64_t day) {

    const int n = config.gridSize;
    const std::uint64_t totalCells = currentGrid.totalCells();

    // Step 1: Count the population at the beginning of this day.
    PopulationCounts counts = countPopulation();

    double infectedFraction =
        static_cast<double>(counts.infected) / totalCells;

    // Step 2: Update lockdown status using the current infected fraction.
    if (!lockdownActive &&
        infectedFraction > config.lockdownOnThreshold) {

        lockdownActive = true;
    }
    else if (lockdownActive &&
             infectedFraction < config.lockdownOffThreshold) {

        lockdownActive = false;
    }

    // Step 3: Calculate the effective infection probability parameter.
    double betaEffective =
        config.beta * config.maskMultiplier;

    if (lockdownActive) {
        betaEffective *= config.lockdownMultiplier;
    }

    // Step 4: Process every cell using the current grid.
    for (int row = 0; row < n; ++row) {

        for (int col = 0; col < n; ++col) {

            const Cell& currentCell = currentGrid.at(row, col);
            Cell& nextCell = nextGrid.at(row, col);

            std::uint64_t cellIndex =
                static_cast<std::uint64_t>(row) * n + col;

            // Case 1: Susceptible individual.
            if (currentCell.state == State::Susceptible) {

                int infectedNeighbours = 0;

                // Check all eight neighbouring cells.
                for (int dr = -1; dr <= 1; ++dr) {

                    for (int dc = -1; dc <= 1; ++dc) {

                        if (dr == 0 && dc == 0) {
                            continue;
                        }

                        int neighbourRow = row + dr;
                        int neighbourCol = col + dc;

                        // Ignore neighbours outside the grid.
                        if (neighbourRow < 0 || neighbourRow >= n ||
                            neighbourCol < 0 || neighbourCol >= n) {
                            continue;
                        }

                        if (currentGrid.at(
                                neighbourRow, neighbourCol
                            ).state == State::Infected) {

                            ++infectedNeighbours;
                        }
                    }
                }

                // Calculate probability of infection.
                double infectionProbability =
                    1.0 - std::pow(
                        1.0 - betaEffective,
                        infectedNeighbours
                    );

                double randomValue = deterministicRandom(
                    config.seed,
                    day,
                    cellIndex,
                    0
                );

                if (randomValue < infectionProbability) {

                    nextCell.state = State::Infected;
                    nextCell.infectionDays = 0;

                } else {

                    nextCell = currentCell;
                }
            }

            // Case 2: Currently infected individual.
            else if (currentCell.state == State::Infected) {

                int updatedInfectionDays =
                    currentCell.infectionDays + 1;

                if (updatedInfectionDays >=
                    config.infectionDuration) {

                    // Use stream 1 for the mortality decision.
                    double randomValue = deterministicRandom(
                        config.seed,
                        day,
                        cellIndex,
                        1
                    );

                    if (randomValue <
                        config.mortalityProbability) {

                        nextCell.state = State::Dead;

                    } else {

                        nextCell.state = State::Recovered;
                    }

                    nextCell.infectionDays = updatedInfectionDays;

                } else {

                    nextCell.state = State::Infected;
                    nextCell.infectionDays = updatedInfectionDays;
                }
            }

            // Case 3: Recovered, vaccinated, or dead individual.
            else {

                nextCell = currentCell;
            }
        }
    }

    // Step 5: Swap grids after processing every cell.
    // The newly calculated grid becomes the current grid.
    std::swap(currentGrid, nextGrid);
}
bool Simulation::hasInfections() const {
    return countPopulation().infected > 0;
}
double Simulation::getEffectiveBeta() const {

    double betaEffective =
        config.beta * config.maskMultiplier;

    if (lockdownActive) {
        betaEffective *= config.lockdownMultiplier;
    }

    return betaEffective;
}
std::uint64_t Simulation::calculateChecksum() const {

    std::uint64_t hash = 14695981039346656037ULL;

    auto addValue = [&hash](std::uint64_t value) {

        for (int i = 0; i < 8; ++i) {

            hash ^= (value >> (i * 8)) & 0xFF;
            hash *= 1099511628211ULL;
        }
    };

    const int n = config.gridSize;

    for (int row = 0; row < n; ++row) {

        for (int col = 0; col < n; ++col) {

            const Cell& cell = currentGrid.at(row, col);

            // Include the cell's health state.
            addValue(static_cast<std::uint64_t>(cell.state));

            // Include the infection-day counter.
            addValue(
                static_cast<std::uint64_t>(cell.infectionDays)
            );
        }
    }

    return hash;
}