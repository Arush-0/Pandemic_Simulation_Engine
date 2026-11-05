// Name: Arush Samanth
// Roll Number: MT26030
#include "Simulation.h"
#include "CSVWriter.h"
#include "CLI.h"
#include <iostream>
#include <exception>
#include <string>

int main(int argc, char* argv[]) {

    try {

        // Step 1: Create simulation configuration.
        SimulationConfig config;
        std::string outputFile;
        parseCommandLine(argc, argv, config, outputFile);
        // Step 2: Create and initialize simulation.
        Simulation simulation(config);
        simulation.initialize();

        // Step 3: Create CSV writer.
        CSVWriter writer(outputFile);

        if (!writer.isOpen()) {
            std::cerr << "Unable to create CSV file.\n";
            return 1;
        }

        // Step 4: Write CSV header.
        writer.writeHeader();

        // Step 5: Write initial population (Day 0).
        writer.writeRow(0, simulation);

        std::cout << "Simulation started.\n";

        // Step 6: Run simulation day by day.
        for (int day = 1;
             day <= config.maxDays && simulation.hasInfections();
             ++day) {

            if (config.execution == "thread-pool")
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
            else if (config.division == "interleaved")
            {
                simulation.simulateDayParallelInterleaved(day, config.threadCount);
            }

            // Record daily statistics.
            writer.writeRow(day, simulation);

            std::cout << "Day " << day
                      << " completed. Infected: "
                      << simulation.countPopulation().infected
                      << '\n';
        }

        std::cout << "\nSimulation completed successfully.\n";
        std::cout << "CSV saved to " << outputFile << std::endl;

    }
    catch (const std::exception& error) {

        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
