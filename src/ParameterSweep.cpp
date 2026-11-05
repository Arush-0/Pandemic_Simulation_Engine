// Name: Arush Samanth
// Roll Number: MT26030
#include "ParameterSweep.h"

#include <chrono>
#include <fstream>
#include <future>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <thread>
#include <vector>

static SweepSummary runSingleSimulation(
    const SimulationConfig& baseConfig,
    double beta,
    double vaccinationFraction,
    std::uint64_t seed,
    std::size_t runId,
    int threadCount = 1
)
{
    SimulationConfig config = baseConfig;

    config.beta = beta;
    config.vaccinationFraction = vaccinationFraction;
    config.seed = seed;

    // Thread count is configurable for Part D4.
    config.threadCount = threadCount;
    config.execution = threadCount > 1 ? "thread-pool" : "thread-per-day";
    config.snapshotInterval = 0;
    config.asyncSnapshots = false;

    Simulation simulation(config);
    simulation.initialize();

    SweepSummary summary;
    summary.runId = runId;
    summary.beta = beta;
    summary.vaccinationFraction = vaccinationFraction;
    summary.seed = seed;

    const double totalCells =
        static_cast<double>(config.gridSize) * config.gridSize;

    auto updatePeak = [&](int day)
    {
        const PopulationCounts counts = simulation.countPopulation();

        const double infectedFraction =
            counts.infected / totalCells;

        if (infectedFraction > summary.peakInfectedFraction)
        {
            summary.peakInfectedFraction = infectedFraction;
            summary.peakDay = day;
        }
    };

    // Include the initial population (day 0).
    updatePeak(0);

    for (int day = 1;
         day <= config.maxDays && simulation.hasInfections();
         ++day)
    {
        if (config.threadCount > 1)
        {
            simulation.simulateDayThreadPool(day);
        }
        else
        {
            simulation.simulateDay(day);
        }

        summary.daysSimulated = day;
        updatePeak(day);
    }

    const PopulationCounts finalCounts =
        simulation.countPopulation();

    summary.totalInfected =
        finalCounts.infected +
        finalCounts.recovered +
        finalCounts.dead;

    summary.totalDeaths = finalCounts.dead;

    return summary;
}


#include <chrono>
#include <fstream>
#include <future>
#include <iostream>
#include <thread>

void ParameterSweep::run(
    const SimulationConfig& baseConfig,
    const SweepConfig& sweepConfig
)
{
    if (sweepConfig.concurrency <= 0)
        throw std::invalid_argument("Sweep concurrency must be positive.");

    if (sweepConfig.timeLimitSeconds < 0)
        throw std::invalid_argument("Sweep time limit cannot be negative.");

    if (sweepConfig.betaValues.empty() ||
        sweepConfig.vaccinationValues.empty() ||
        sweepConfig.seeds.empty())
        throw std::invalid_argument("Sweep parameter lists cannot be empty.");

    for (double beta : sweepConfig.betaValues)
        if (beta < 0.0 || beta > 1.0)
            throw std::invalid_argument("Sweep beta must be between 0 and 1.");

    for (double vaccination : sweepConfig.vaccinationValues)
        if (vaccination < 0.0 || vaccination > 1.0)
            throw std::invalid_argument(
                "Sweep vaccination fraction must be between 0 and 1."
            );

    struct RunParameters
    {
        double beta;
        double vaccination;
        std::uint64_t seed;
        std::size_t runId;
    };

    using CompletionTime = std::chrono::steady_clock::time_point;

    struct ActiveRun
    {
        std::size_t runId;
        std::future<SweepSummary> result;
        std::shared_ptr<CompletionTime> completedAt;
    };

    std::vector<RunParameters> runs;

    for (double beta : sweepConfig.betaValues)
        for (double vaccination : sweepConfig.vaccinationValues)
            for (std::uint64_t seed : sweepConfig.seeds)
                runs.push_back({
                    beta, vaccination, seed, runs.size() + 1
                });

    std::ofstream output(sweepConfig.outputFile);

    if (!output.is_open())
        throw std::runtime_error(
            "Unable to open sweep CSV: " + sweepConfig.outputFile
        );

    output
        << "run_id,beta,vaccination,seed,"
        << "peak_infected_fraction,peak_day,"
        << "total_infected,total_deaths,days_simulated\n";

    const std::size_t totalRuns = runs.size();
    std::size_t nextRun = 0;
    std::size_t successfulRuns = 0;
    std::size_t failedRuns = 0;

    std::vector<ActiveRun> activeRuns;

    const auto startTime = std::chrono::steady_clock::now();
    const auto deadline = startTime +
        std::chrono::seconds(sweepConfig.timeLimitSeconds);

    auto timeLimitReached = [&]()
    {
        return sweepConfig.timeLimitSeconds > 0 &&
               std::chrono::steady_clock::now() >= deadline;
    };

    auto submitRun = [&](const RunParameters& parameters)
    {
        auto completedAt = std::make_shared<CompletionTime>();

        auto result = std::async(
            std::launch::async,
            [baseConfig, parameters, completedAt]()
            {
                SweepSummary summary = runSingleSimulation(
                    baseConfig,
                    parameters.beta,
                    parameters.vaccination,
                    parameters.seed,
                    parameters.runId,
                    baseConfig.threadCount
                );

                *completedAt = std::chrono::steady_clock::now();
                return summary;
            }
        );

        activeRuns.push_back({
            parameters.runId,
            std::move(result),
            std::move(completedAt)
        });
    };

    auto collectRun = [&](std::size_t index)
    {
        ActiveRun& active = activeRuns[index];

        try
        {
            SweepSummary summary = active.result.get();

            output
                << summary.runId << ","
                << summary.beta << ","
                << summary.vaccinationFraction << ","
                << summary.seed << ","
                << summary.peakInfectedFraction << ","
                << summary.peakDay << ","
                << summary.totalInfected << ","
                << summary.totalDeaths << ","
                << summary.daysSimulated << "\n";

            output.flush();

            if (!output)
                throw std::runtime_error("Failed to write sweep CSV.");

            ++successfulRuns;
        }
        catch (const std::exception& error)
        {
            ++failedRuns;
            std::cerr << "Run " << active.runId
                      << " failed: " << error.what() << '\n';
        }

        activeRuns.erase(activeRuns.begin() + index);

        std::cout << successfulRuns + failedRuns << "/"
                  << totalRuns << " runs processed.\n";
    };

    std::cout << "Parameter sweep started: "
              << totalRuns << " runs.\n";

    // Initially submit up to the concurrency limit.
    while (nextRun < totalRuns &&
           activeRuns.size() <
               static_cast<std::size_t>(sweepConfig.concurrency) &&
           !timeLimitReached())
    {
        submitRun(runs[nextRun++]);
    }

    // Collect completed runs in the order their tasks finished.
    while (!activeRuns.empty())
    {
        std::size_t earliestIndex = activeRuns.size();
        CompletionTime earliestCompletion =
            CompletionTime::max();

        for (std::size_t i = 0; i < activeRuns.size(); ++i)
        {
            if (activeRuns[i].result.wait_for(
                    std::chrono::milliseconds(0)
                ) == std::future_status::ready &&
                *activeRuns[i].completedAt < earliestCompletion)
            {
                earliestCompletion = *activeRuns[i].completedAt;
                earliestIndex = i;
            }
        }

        if (timeLimitReached())
            break;

        if (earliestIndex < activeRuns.size())
        {
            collectRun(earliestIndex);

            if (nextRun < totalRuns)
                submitRun(runs[nextRun++]);
        }
        else
        {
            std::this_thread::sleep_for(
                std::chrono::milliseconds(1)
            );
        }
    }

    // Wait for all tasks that had already started.
    while (!activeRuns.empty())
        collectRun(0);

    const std::size_t notStartedRuns = totalRuns - nextRun;

    std::cout << "\nSweep completed.\n"
              << "Successful runs: " << successfulRuns << '\n'
              << "Failed runs: " << failedRuns << '\n'
              << "Not-started runs: " << notStartedRuns << '\n'
              << "Results saved to: " << sweepConfig.outputFile << '\n';
}
