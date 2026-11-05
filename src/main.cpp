// Name: Arush Samanth
// Roll Number: MT26030
#include "Simulation.h"
#include "CSVWriter.h"
#include "CLI.h"
#include "SnapshotWriter.h"
#include "ParameterSweep.h"
#include <iostream>
#include <exception>
#include <string>
#include <future>
#include <deque>
#include <utility>

int main(int argc, char* argv[]) {

    try {

        // Step 1: Create simulation configuration.
        SimulationConfig config;
        std::string outputFile;
        SweepConfig sweepConfig;
        parseCommandLine(
            argc, argv, config, outputFile, sweepConfig
        );

        // Run parameter sweep independently of normal simulation mode.
        if (sweepConfig.enabled) {
            ParameterSweep::run(config, sweepConfig);
            return 0;
        }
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

        // Track asynchronous snapshot-writing tasks.
        std::deque<std::future<bool>> pendingSnapshots;
        int snapshotFailures = 0;

        auto collectOldestSnapshot = [&]() {
            try {
                if (!pendingSnapshots.front().get()) {
                    ++snapshotFailures;
                    std::cerr << "Snapshot write failed.\n";
                }
            }
            catch (const std::exception& error) {
                ++snapshotFailures;
                std::cerr << "Snapshot task failed: "
                          << error.what() << '\n';
            }
            pendingSnapshots.pop_front();
        };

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

            // Save a snapshot every K days.
            if (config.snapshotInterval > 0 &&
                day % config.snapshotInterval == 0) {

                const std::string filename =
                    "results/snapshot_day_" + std::to_string(day) + ".ppm";

                if (config.asyncSnapshots) {
                    // Wait for the oldest task if the pending limit is reached.
                    if (pendingSnapshots.size() >=
                        static_cast<std::size_t>(config.maxPendingSnapshots)) {
                        collectOldestSnapshot();
                    }

                    // Copy the grid so the writer cannot observe later changes.
                    Grid snapshot = simulation.getGridSnapshot();

                    pendingSnapshots.push_back(
                        std::async(
                            std::launch::async,
                            [snapshot = std::move(snapshot),
                             filename,
                             latency = config.ioLatencyMs]() {
                                return SnapshotWriter::writePPM(
                                    snapshot, filename, latency
                                );
                            }
                        )
                    );
                }
                else {
                    // Blocking write: finish before continuing the simulation.
                    if (!SnapshotWriter::writePPM(
                            simulation.getGridSnapshot(),
                            filename,
                            config.ioLatencyMs)) {
                        ++snapshotFailures;
                        std::cerr << "Snapshot write failed: "
                                  << filename << '\n';
                    }
                }

                std::cout << "Snapshot scheduled: "
                          << filename << '\n';
            }

            std::cout << "Day " << day
                      << " completed. Infected: "
                      << simulation.countPopulation().infected
                      << '\n';
        }

        // Wait for all remaining asynchronous snapshot writes.
        while (!pendingSnapshots.empty()) {
            collectOldestSnapshot();
        }

        std::cout << "\nSimulation completed successfully.\n";
        std::cout << "CSV saved to " << outputFile << std::endl;

        if (config.snapshotInterval > 0) {
            std::cout << "Snapshot failures: "
                      << snapshotFailures << '\n';
        }

    }
    catch (const std::exception& error) {

        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
