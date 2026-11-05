// Name: Arush Samanth
// Roll Number: MT26030
#include "CSVWriter.h"

#include <stdexcept>

CSVWriter::CSVWriter(const std::string& filename) {

    file.open(filename);

    if (!file.is_open()) {
        throw std::runtime_error("Unable to open CSV file: " + filename);
    }
}

void CSVWriter::writeHeader() {

    file << "day,S,I,R,V,D,beta_eff,checksum\n";
}

void CSVWriter::writeRow(
    std::uint64_t day,
    const Simulation& simulation
) {

    PopulationCounts counts = simulation.countPopulation();

    file << day << ","
         << counts.susceptible << ","
         << counts.infected << ","
         << counts.recovered << ","
         << counts.vaccinated << ","
         << counts.dead << ","
         << simulation.getEffectiveBeta() << ","
         << simulation.calculateChecksum()
         << "\n";

    if (!file) {
        throw std::runtime_error("Failed to write simulation data to CSV");
    }
}

bool CSVWriter::isOpen() const {
    return file.is_open();
}
