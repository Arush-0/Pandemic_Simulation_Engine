// Name: Arush Samanth
// Roll Number: MT26030
#include "Simulation.h"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char* argv[])
{
    if (argc != 7)
    {
        std::cerr
            << "Usage: performance_benchmark "
            << "<grid-size> <days> <threads> <chunks> "
            << "<execution> <division>\n";
        return 1;
    }

    try
    {
        SimulationConfig config;

        config.gridSize = std::stoi(argv[1]);
        config.maxDays = std::stoi(argv[2]);
        config.threadCount = std::stoi(argv[3]);
        config.chunkCount = std::stoi(argv[4]);
        config.execution = argv[5];
        config.division = argv[6];

        if (config.gridSize <= 0 ||
            config.maxDays <= 0 ||
            config.threadCount <= 0 ||
            config.chunkCount <= 0)
        {
            throw std::invalid_argument(
                "All numeric arguments must be positive."
            );
        }

        if (config.execution != "sequential" &&
            config.execution != "thread-pool" &&
            config.execution != "thread-per-day")
        {
            throw std::invalid_argument("Invalid execution mode.");
        }

        if (config.division != "rows" &&
            config.division != "blocks" &&
            config.division != "interleaved")
        {
            throw std::invalid_argument("Invalid division strategy.");
        }

        config.snapshotInterval = 0;
        config.asyncSnapshots = false;

        Simulation simulation(config);
        simulation.initialize();

        const auto start = std::chrono::steady_clock::now();

        for (int day = 1; day <= config.maxDays; ++day)
        {
            if (config.execution == "sequential")
            {
                simulation.simulateDay(day);
            }
            else if (config.execution == "thread-pool")
            {
                simulation.simulateDayThreadPool(day);
            }
            else if (config.threadCount == 1)
            {
                simulation.simulateDay(day);
            }
            else if (config.division == "rows")
            {
                simulation.simulateDayParallel(day, config.threadCount);
            }
            else if (config.division == "blocks")
            {
                simulation.simulateDayParallelBlocks(day, config.threadCount);
            }
            else
            {
                simulation.simulateDayParallelInterleaved(day, config.threadCount);
            }
        }

        const auto end = std::chrono::steady_clock::now();

        const double elapsed =
            std::chrono::duration<double>(end - start).count();

        std::cout << std::fixed << std::setprecision(6)
                  << elapsed << '\n';

        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Benchmark error: " << error.what() << '\n';
        return 1;
    }
}
