// Name: Arush Samanth
// Roll Number: MT26030
#ifndef CLI_H
#define CLI_H

#include "Simulation.h"
#include "ParameterSweep.h"

#include <string>

// Parses command-line arguments and updates simulation configuration.
void parseCommandLine(
    int argc,
    char* argv[],
    SimulationConfig& config,
    std::string& outputFile,
    SweepConfig& sweepConfig
);

#endif
