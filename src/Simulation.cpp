// Name: Arush Samanth
// Roll Number: MT26030
#include "Simulation.h"
#include "Random.h"
#include <thread>
#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>
#include <vector>
#include <memory>

// Constructor
Simulation::Simulation(const SimulationConfig& cfg)
    : config(cfg),
      currentGrid(cfg.gridSize),
      nextGrid(cfg.gridSize),
      threadPool(
          cfg.execution == "thread-pool"
              ? std::make_unique<ThreadPool>(
                    static_cast<std::size_t>(cfg.threadCount)
                )
              : nullptr
      )
{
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
        config.initialInfected < 0)
    {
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
        population - vaccinatedCount)
    {
        throw std::invalid_argument(
            "Not enough susceptible individuals for initial infections"
        );
    }
}

// Initialize population
void Simulation::initialize()
{
    const std::uint64_t population = currentGrid.totalCells();

    std::vector<std::uint64_t> indices(population);

    std::iota(indices.begin(), indices.end(), 0);

    // Deterministically shuffle population indices.
    for (std::uint64_t i = population; i > 1; --i)
    {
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

    for (std::uint64_t i = 0; i < vaccinatedCount; ++i)
    {
        const std::uint64_t index = indices[i];

        int row = static_cast<int>(index / config.gridSize);
        int col = static_cast<int>(index % config.gridSize);

        currentGrid.at(row, col).state = State::Vaccinated;
    }

    // Infect initial susceptible individuals.
    std::uint64_t infectedCount = 0;

    for (std::uint64_t i = vaccinatedCount;
         i < population &&
         infectedCount < static_cast<std::uint64_t>(
             config.initialInfected
         );
         ++i)
    {
        const std::uint64_t index = indices[i];

        int row = static_cast<int>(index / config.gridSize);
        int col = static_cast<int>(index % config.gridSize);

        currentGrid.at(row, col).state = State::Infected;
        currentGrid.at(row, col).infectionDays = 0;

        ++infectedCount;
    }
}

// Count population in each state
PopulationCounts Simulation::countPopulation() const
{
    PopulationCounts counts;

    int n = currentGrid.getSize();

    for (int row = 0; row < n; ++row)
    {
        for (int col = 0; col < n; ++col)
        {
            State state = currentGrid.at(row, col).state;

            switch (state)
            {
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

// Process a range of rows. This function can be used by sequential
// execution as well as parallel worker threads.
// Process a range of rows using the common block-processing logic.
void Simulation::processRows(
    std::uint64_t day,
    double betaEffective,
    int startRow,
    int endRow
)
{
    processBlock(
        day,
        betaEffective,
        startRow,
        endRow,
        0,
        config.gridSize
    );
}

// Process a rectangular section of the grid.
void Simulation::processBlock(
    std::uint64_t day,
    double betaEffective,
    int startRow,
    int endRow,
    int startCol,
    int endCol
)
{
    const int n = config.gridSize;

    for (int row = startRow; row < endRow; ++row)
    {
        for (int col = startCol; col < endCol; ++col)
        {
            const Cell& currentCell = currentGrid.at(row, col);
            Cell& nextCell = nextGrid.at(row, col);

            std::uint64_t cellIndex =
                static_cast<std::uint64_t>(row) * n + col;

            // Case 1: Susceptible individual.
            if (currentCell.state == State::Susceptible)
            {
                int infectedNeighbours = 0;

                // Check all eight neighbouring cells.
                for (int dr = -1; dr <= 1; ++dr)
                {
                    for (int dc = -1; dc <= 1; ++dc)
                    {
                        if (dr == 0 && dc == 0)
                        {
                            continue;
                        }

                        int neighbourRow = row + dr;
                        int neighbourCol = col + dc;

                        // Ignore neighbours outside the grid.
                        if (neighbourRow < 0 || neighbourRow >= n ||
                            neighbourCol < 0 || neighbourCol >= n)
                        {
                            continue;
                        }

                        if (currentGrid.at(
                                neighbourRow, neighbourCol
                            ).state == State::Infected)
                        {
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

                if (randomValue < infectionProbability)
                {
                    nextCell.state = State::Infected;
                    nextCell.infectionDays = 0;
                }
                else
                {
                    nextCell = currentCell;
                }
            }

            // Case 2: Currently infected individual.
            else if (currentCell.state == State::Infected)
            {
                int updatedInfectionDays =
                    currentCell.infectionDays + 1;

                if (updatedInfectionDays >= config.infectionDuration)
                {
                    // Use stream 1 for the mortality decision.
                    double randomValue = deterministicRandom(
                        config.seed,
                        day,
                        cellIndex,
                        1
                    );

                    if (randomValue < config.mortalityProbability)
                    {
                        nextCell.state = State::Dead;
                    }
                    else
                    {
                        nextCell.state = State::Recovered;
                    }

                    nextCell.infectionDays = updatedInfectionDays;
                }
                else
                {
                    nextCell.state = State::Infected;
                    nextCell.infectionDays = updatedInfectionDays;
                }
            }

            // Case 3: Recovered, vaccinated, or dead individual.
            else
            {
                nextCell = currentCell;
            }
        }
    }
}

// Sequential simulation: process all rows using processRows().
void Simulation::simulateDay(std::uint64_t day)
{
    const std::uint64_t totalCells = currentGrid.totalCells();

    // Update lockdown using the population at the beginning of the day.
    PopulationCounts counts = countPopulation();

    double infectedFraction =
        static_cast<double>(counts.infected) / totalCells;

    if (!lockdownActive &&
        infectedFraction > config.lockdownOnThreshold)
    {
        lockdownActive = true;
    }
    else if (lockdownActive &&
             infectedFraction < config.lockdownOffThreshold)
    {
        lockdownActive = false;
    }

    // Calculate the effective infection parameter.
    const double betaEffective = getEffectiveBeta();

    // Process the complete grid sequentially.
    processRows(day, betaEffective, 0, config.gridSize);

    // Swap only after every cell has been processed.
    std::swap(currentGrid, nextGrid);
}

// Parallel simulation using horizontal row strips.
void Simulation::simulateDayParallel(
    std::uint64_t day,
    int threadCount
)
{
    if (threadCount <= 0 || config.chunkCount <= 0)
    {
        throw std::invalid_argument(
            "Thread count and chunk count must be positive"
        );
    }

    const int n = config.gridSize;
    const int chunkCount = config.chunkCount;

    // Update lockdown once, before starting worker threads.
    const std::uint64_t totalCells = currentGrid.totalCells();
    PopulationCounts counts = countPopulation();

    double infectedFraction =
        static_cast<double>(counts.infected) / totalCells;

    if (!lockdownActive &&
        infectedFraction > config.lockdownOnThreshold)
    {
        lockdownActive = true;
    }
    else if (lockdownActive &&
             infectedFraction < config.lockdownOffThreshold)
    {
        lockdownActive = false;
    }

    const double betaEffective = getEffectiveBeta();

    // Create exactly C threads, one for each row strip.
    std::vector<std::thread> workers;

    const int baseRows = n / chunkCount;
    const int extraRows = n % chunkCount;

    int startRow = 0;

    for (int chunk = 0; chunk < chunkCount; ++chunk)
    {
        const int rowsForThisThread =
            baseRows + (chunk < extraRows ? 1 : 0);

        const int endRow = startRow + rowsForThisThread;

        workers.emplace_back(
            &Simulation::processRows,
            this,
            day,
            betaEffective,
            startRow,
            endRow
        );

        startRow = endRow;
    }

    // Join every thread before swapping grids.
    for (std::thread& worker : workers)
    {
        worker.join();
    }

    std::swap(currentGrid, nextGrid);
}

// Parallel simulation using a two-dimensional square-block layout.
void Simulation::simulateDayParallelBlocks(
    std::uint64_t day,
    int threadCount
)
{
    if (threadCount <= 0 || config.chunkCount <= 0)
    {
        throw std::invalid_argument(
            "Thread count and chunk count must be positive"
        );
    }

    const int n = config.gridSize;
    const int chunkCount = config.chunkCount;

    // Update lockdown once, before starting worker threads.
    const std::uint64_t totalCells = currentGrid.totalCells();
    PopulationCounts counts = countPopulation();

    double infectedFraction =
        static_cast<double>(counts.infected) / totalCells;

    if (!lockdownActive &&
        infectedFraction > config.lockdownOnThreshold)
    {
        lockdownActive = true;
    }
    else if (lockdownActive &&
             infectedFraction < config.lockdownOffThreshold)
    {
        lockdownActive = false;
    }

    const double betaEffective = getEffectiveBeta();

    // Divide the grid into exactly C rectangular blocks.
    const int blockRows = static_cast<int>(
        std::sqrt(static_cast<double>(chunkCount))
    );

    const int baseBlocksPerBand = chunkCount / blockRows;
    const int extraBlocks = chunkCount % blockRows;

    std::vector<std::thread> workers;

    for (int blockRow = 0; blockRow < blockRows; ++blockRow)
    {
        const int blocksInBand =
            baseBlocksPerBand + (blockRow < extraBlocks ? 1 : 0);

        const int startRow = blockRow * n / blockRows;
        const int endRow = (blockRow + 1) * n / blockRows;

        for (int blockCol = 0;
             blockCol < blocksInBand;
             ++blockCol)
        {
            const int startCol =
                blockCol * n / blocksInBand;

            const int endCol =
                (blockCol + 1) * n / blocksInBand;

            workers.emplace_back(
                [this, day, betaEffective,
                 startRow, endRow, startCol, endCol]()
                {
                    processBlock(
                        day,
                        betaEffective,
                        startRow,
                        endRow,
                        startCol,
                        endCol
                    );
                }
            );
        }
    }

    // Join all C threads before swapping grids.
    for (std::thread& worker : workers)
    {
        worker.join();
    }

    std::swap(currentGrid, nextGrid);
}


// Parallel simulation using cyclically interleaved rows.
void Simulation::simulateDayParallelInterleaved(
    std::uint64_t day,
    int threadCount
)
{
    if (threadCount <= 0)
    {
        throw std::invalid_argument(
            "Thread count must be positive"
        );
    }

    const int n = config.gridSize;
    const int chunkCount = config.chunkCount;

    // Update lockdown once, before starting worker threads.
    const std::uint64_t totalCells = currentGrid.totalCells();
    PopulationCounts counts = countPopulation();

    double infectedFraction =
        static_cast<double>(counts.infected) / totalCells;

    if (!lockdownActive &&
        infectedFraction > config.lockdownOnThreshold)
    {
        lockdownActive = true;
    }
    else if (lockdownActive &&
             infectedFraction < config.lockdownOffThreshold)
    {
        lockdownActive = false;
    }

    const double betaEffective = getEffectiveBeta();

    std::vector<std::thread> workers;

    // Each of the C workers processes cyclically interleaved rows.
    for (int workerIndex = 0;
         workerIndex < chunkCount;
         ++workerIndex)
    {
        workers.emplace_back(
            [this, day, betaEffective, workerIndex,
             chunkCount, n]()
            {
                for (int row = workerIndex;
                     row < n;
                     row += chunkCount)
                {
                    processBlock(
                        day,
                        betaEffective,
                        row,
                        row + 1,
                        0,
                        n
                    );
                }
            }
        );
    }

    // Join all C workers before swapping the grids.
    for (std::thread& worker : workers)
    {
        worker.join();
    }

    std::swap(currentGrid, nextGrid);
}

void Simulation::simulateDayThreadPool(std::uint64_t day)
{
    if (!threadPool)
    {
        throw std::logic_error(
            "Thread pool is not initialized."
        );
    }

    const int n = config.gridSize;
    const int threadCount = std::min(config.threadCount, n);

    if (threadCount <= 0)
    {
        throw std::invalid_argument(
            "Thread count must be positive"
        );
    }

    // Update lockdown once, before submitting tasks.
    const std::uint64_t totalCells = currentGrid.totalCells();
    PopulationCounts counts = countPopulation();

    double infectedFraction =
        static_cast<double>(counts.infected) / totalCells;

    if (!lockdownActive &&
        infectedFraction > config.lockdownOnThreshold)
    {
        lockdownActive = true;
    }
    else if (lockdownActive &&
             infectedFraction < config.lockdownOffThreshold)
    {
        lockdownActive = false;
    }

    const double betaEffective = getEffectiveBeta();

    std::vector<std::future<void>> futures;

    if (config.division == "rows")
    {
        const int chunkCount = config.chunkCount;

        const int baseRows = n / chunkCount;
        const int extraRows = n % chunkCount;

        int startRow = 0;

        for (int chunk = 0; chunk < chunkCount; ++chunk)
        {
            const int rowsForTask =
                baseRows + (chunk < extraRows ? 1 : 0);

            const int endRow = startRow + rowsForTask;

            futures.push_back(threadPool->enqueue(
                [this, day, betaEffective, startRow, endRow]()
                {
                    processRows(
                        day, betaEffective, startRow, endRow
                    );
                }
            ));

            startRow = endRow;
        }
    }
    else if (config.division == "blocks")
    {
        const int chunkCount = config.chunkCount;

        const int blockRows = static_cast<int>(
            std::sqrt(static_cast<double>(chunkCount))
        );

        const int baseBlocksPerBand = chunkCount / blockRows;
        const int extraBlocks = chunkCount % blockRows;


        for (int blockRow = 0; blockRow < blockRows; ++blockRow)
        {
            const int blocksInBand =
                baseBlocksPerBand + (blockRow < extraBlocks ? 1 : 0);

            const int startRow = blockRow * n / blockRows;
            const int endRow = (blockRow + 1) * n / blockRows;

            for (int blockCol = 0;
                 blockCol < blocksInBand;
                 ++blockCol)
            {
                const int startCol =
                    blockCol * n / blocksInBand;

                const int endCol =
                    (blockCol + 1) * n / blocksInBand;

                futures.push_back(threadPool->enqueue(
                    [this, day, betaEffective,
                     startRow, endRow, startCol, endCol]()
                    {
                        processBlock(
                            day,
                            betaEffective,
                            startRow,
                            endRow,
                            startCol,
                            endCol
                        );
                    }
                ));

            }
        }
    }
    else if (config.division == "interleaved")
    {
        const int chunkCount = config.chunkCount;

        for (int chunk = 0; chunk < chunkCount; ++chunk)
        {
            futures.push_back(threadPool->enqueue(
                [this, day, betaEffective, chunk, chunkCount, n]()
                {
                    for (int row = chunk;
                         row < n;
                         row += chunkCount)
                    {
                        processBlock(
                            day,
                            betaEffective,
                            row,
                            row + 1,
                            0,
                            n
                        );
                    }
                }
            ));
        }
    }
    else
    {
        throw std::invalid_argument("Unknown grid division strategy.");
    }

    // Wait for all submitted tasks and propagate task exceptions.
    for (std::future<void>& future : futures)
    {
        future.get();
    }

    // Swap only after every task has completed.
    std::swap(currentGrid, nextGrid);
}

// Return an independent copy of the current grid for snapshot writing.
Grid Simulation::getGridSnapshot() const
{
    return currentGrid;
}

// Check whether any infections remain.
bool Simulation::hasInfections() const
{
    return countPopulation().infected > 0;
}

// Get the effective infection parameter.
double Simulation::getEffectiveBeta() const
{
    double betaEffective =
        config.beta * config.maskMultiplier;

    if (lockdownActive)
    {
        betaEffective *= config.lockdownMultiplier;
    }

    return betaEffective;
}

// Calculate a checksum of the complete grid.
std::uint64_t Simulation::calculateChecksum() const
{
    std::uint64_t hash = 14695981039346656037ULL;

    auto addValue = [&hash](std::uint64_t value)
    {
        for (int i = 0; i < 8; ++i)
        {
            hash ^= (value >> (i * 8)) & 0xFF;
            hash *= 1099511628211ULL;
        }
    };

    const int n = config.gridSize;

    for (int row = 0; row < n; ++row)
    {
        for (int col = 0; col < n; ++col)
        {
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