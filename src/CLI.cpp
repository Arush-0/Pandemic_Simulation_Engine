// Name: Arush Samanth
// Roll Number: MT26030
#include "CLI.h"

#include <iostream>
#include <stdexcept>
#include <string>
#include <limits>

// Display available command-line options.
static void printHelp() {

    std::cout
        << "Pandemic Simulation\n\n"
        << "Usage: ./build/pandemic_sim [options]\n\n"
        << "Options:\n"
        << "  --grid <N>             Grid size (default: 1000)\n"
        << "  --days <N>             Maximum simulation days (default: 200)\n"
        << "  --threads <N>          Number of simulation threads (default: 1)\n"
        << "  --chunks <C>           Number of tasks/chunks per day (default: 4)\n"
        << "  --division <type>      Grid division: rows, blocks or interleaved (default: rows)\n"
        << "  --execution <mode>     Execution: thread-per-day or thread-pool (default: thread-per-day)\n"
        << "  --seed <N>             Random seed (default: 42)\n"
        << "  --beta <value>         Infection probability (default: 0.08)\n"
        << "  --duration <N>         Infection duration (default: 7)\n"
        << "  --mortality <value>    Mortality probability (default: 0.01)\n"
        << "  --initial-infected <N> Initial infected population (default: 10)\n"
        << "  --vaccination <value>  Vaccination fraction (default: 0)\n"
        << "  --mask <value>         Mask multiplier (default: 1)\n"
        << "  --lockdown <value>     Lockdown multiplier (default: 0.3)\n"
        << "  --lockdown-on <value>  Lockdown activation threshold (default: 0.02)\n"
        << "  --lockdown-off <value> Lockdown deactivation threshold (default: 0.005)\n"
        << "  --output <filename>    CSV output file\n"
        << "  --help                 Display this help message\n";
}

// Parse command-line arguments.
void parseCommandLine(
    int argc,
    char* argv[],
    SimulationConfig& config,
    std::string& outputFile
) {

    outputFile = "results/sequential.csv";

    for (int i = 1; i < argc; ++i) {

        std::string option = argv[i];

        if (option == "--help") {
            printHelp();
            std::exit(0);
        }

        // Every other option requires a value.
        if (i + 1 >= argc) {
            throw std::invalid_argument(
                "Missing value for option: " + option
            );
        }

        std::string value = argv[++i];

        try {

            if (option == "--grid") {
                config.gridSize = std::stoi(value);
            }
            else if (option == "--days") {
                config.maxDays = std::stoi(value);
            }
            else if (option == "--threads") {
                config.threadCount = std::stoi(value);
            }
            else if (option == "--chunks") {
                config.chunkCount = std::stoi(value);
            }
            else if (option == "--division") {
                config.division = value;
            }
            else if (option == "--execution") {
                config.execution = value;
            }
            else if (option == "--seed") {
                config.seed = std::stoull(value);
            }
            else if (option == "--beta") {
                config.beta = std::stod(value);
            }
            else if (option == "--duration") {
                config.infectionDuration = std::stoi(value);
            }
            else if (option == "--mortality") {
                config.mortalityProbability = std::stod(value);
            }
            else if (option == "--initial-infected") {
                config.initialInfected = std::stoi(value);
            }
            else if (option == "--vaccination") {
                config.vaccinationFraction = std::stod(value);
            }
            else if (option == "--mask") {
                config.maskMultiplier = std::stod(value);
            }
            else if (option == "--lockdown") {
                config.lockdownMultiplier = std::stod(value);
            }
            else if (option == "--lockdown-on") {
                config.lockdownOnThreshold = std::stod(value);
            }
            else if (option == "--lockdown-off") {
                config.lockdownOffThreshold = std::stod(value);
            }
            else if (option == "--output") {
                outputFile = value;
            }
            else {
                throw std::invalid_argument(
                    "Unknown option: " + option
                );
            }

        }
        catch (const std::invalid_argument&) {
            throw std::invalid_argument(
                "Invalid value '" + value + "' for option " + option
            );
        }
        catch (const std::out_of_range&) {
            throw std::invalid_argument(
                "Value out of range for option: " + option
            );
        }
    }
    if (config.threadCount <= 0) {
        throw std::invalid_argument("Thread count must be positive.");
    }

    if (config.chunkCount <= 0) {
        throw std::invalid_argument("Chunk count must be positive.");
    }
    if (config.division != "rows" && config.division != "blocks" && config.division != "interleaved") {
        throw std::invalid_argument(
            "Division must be 'rows', 'blocks', or 'interleaved'."
        );
    }

    if (config.execution != "thread-per-day" &&
        config.execution != "thread-pool") {
        throw std::invalid_argument(
            "Execution must be 'thread-per-day' or 'thread-pool'."
        );
    }

}
