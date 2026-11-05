// Name: Arush Samanth
// Roll Number: MT26030
#ifndef PARAMETER_SWEEP_H
#define PARAMETER_SWEEP_H

#include "Simulation.h"

#include <cstdint>
#include <string>
#include <vector>

struct SweepConfig
{
    bool enabled = false;

    std::vector<double> betaValues = {0.05, 0.08, 0.12};
    std::vector<double> vaccinationValues = {0.0, 0.2, 0.4};
    std::vector<std::uint64_t> seeds = {42, 43, 44};

    int concurrency = 4;
    int timeLimitSeconds = 0;

    std::string outputFile = "results/sweep.csv";
};

struct SweepSummary
{
    std::size_t runId = 0;
    double beta = 0.0;
    double vaccinationFraction = 0.0;
    std::uint64_t seed = 0;

    double peakInfectedFraction = 0.0;
    int peakDay = 0;
    std::uint64_t totalInfected = 0;
    std::uint64_t totalDeaths = 0;
    int daysSimulated = 0;
};

class ParameterSweep
{
public:
    static void run(
        const SimulationConfig& baseConfig,
        const SweepConfig& sweepConfig
    );
};

#endif
