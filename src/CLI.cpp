// Name: Arush Samanth
// Roll Number: MT26030
#include "CLI.h"

#include <iostream>
#include <stdexcept>
#include <string>
#include <limits>
#include <sstream>
#include <vector>


// Split a comma-separated command-line value.
template <typename T>
static std::vector<T> parseCommaSeparated(const std::string& value)
{
    std::vector<T> values;
    std::stringstream stream(value);
    std::string item;

    while (std::getline(stream, item, ','))
    {
        if (item.empty())
            throw std::invalid_argument("Empty item in comma-separated list.");

        std::stringstream itemStream(item);
        T parsedValue{};
        char extra;

        if (!(itemStream >> parsedValue) || (itemStream >> extra))
            throw std::invalid_argument("Invalid item: " + item);

        values.push_back(parsedValue);
    }

    if (values.empty())
        throw std::invalid_argument("Comma-separated list cannot be empty.");

    return values;
}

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
        << "  --snapshot-interval <K> Save a snapshot every K days (0 disables snapshots)\n"
        << "  --async-snapshots      Write snapshots asynchronously\n"
        << "  --max-pending-snapshots <Q> Maximum pending async snapshot writes (default: 2)\n"
        << "  --io-latency <MS>      Artificial delay per snapshot write in milliseconds\n"
        << "  --sweep                Run parameter sweep mode\n"
        << "  --sweep-betas <LIST>   Comma-separated beta values\n"
        << "  --sweep-vaccinations <LIST> Comma-separated vaccination fractions\n"
        << "  --sweep-seeds <LIST>   Comma-separated random seeds\n"
        << "  --sweep-concurrency <R> Maximum simultaneous simulations (default: 4)\n"
        << "  --sweep-time-limit <S> Time limit in seconds (0 means unlimited)\n"
        << "  --sweep-output <FILE>  Sweep summary CSV (default: results/sweep.csv)\n"
        << "  --help                 Display this help message\n";
}

// Parse command-line arguments.
void parseCommandLine(
    int argc,
    char* argv[],
    SimulationConfig& config,
    std::string& outputFile,
    SweepConfig& sweepConfig
) {

    outputFile = "results/sequential.csv";
    sweepConfig.outputFile = "results/sweep.csv";

    for (int i = 1; i < argc; ++i) {

        std::string option = argv[i];

        if (option == "--help") {
            printHelp();
            std::exit(0);
        }

        // Boolean flag: no value is required.
        if (option == "--async-snapshots") {
            config.asyncSnapshots = true;
            continue;
        }

        // Boolean flag: enable parameter sweep mode.
        if (option == "--sweep") {
            sweepConfig.enabled = true;
            continue;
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
            else if (option == "--snapshot-interval") {
                config.snapshotInterval = std::stoi(value);
            }
            else if (option == "--max-pending-snapshots") {
                config.maxPendingSnapshots = std::stoi(value);
            }
            else if (option == "--io-latency") {
                config.ioLatencyMs = std::stoi(value);
            }
            else if (option == "--sweep-betas") {
                sweepConfig.betaValues =
                    parseCommaSeparated<double>(value);
            }
            else if (option == "--sweep-vaccinations") {
                sweepConfig.vaccinationValues =
                    parseCommaSeparated<double>(value);
            }
            else if (option == "--sweep-seeds") {
                sweepConfig.seeds =
                    parseCommaSeparated<std::uint64_t>(value);
            }
            else if (option == "--sweep-concurrency") {
                sweepConfig.concurrency = std::stoi(value);
            }
            else if (option == "--sweep-time-limit") {
                sweepConfig.timeLimitSeconds = std::stoi(value);
            }
            else if (option == "--sweep-output") {
                sweepConfig.outputFile = value;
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

    if (config.snapshotInterval < 0) {
        throw std::invalid_argument("Snapshot interval cannot be negative.");
    }

    if (config.maxPendingSnapshots <= 0) {
        throw std::invalid_argument("Maximum pending snapshots must be positive.");
    }

    if (config.ioLatencyMs < 0) {
        throw std::invalid_argument("I/O latency cannot be negative.");
    }


    if (sweepConfig.concurrency <= 0) {
        throw std::invalid_argument(
            "Sweep concurrency must be positive."
        );
    }

    if (sweepConfig.timeLimitSeconds < 0) {
        throw std::invalid_argument(
            "Sweep time limit cannot be negative."
        );
    }
}