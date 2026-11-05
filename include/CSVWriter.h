// Name: Arush Samanth
// Roll Number: MT26030
#ifndef CSVWRITER_H
#define CSVWRITER_H

#include "Simulation.h"

#include <fstream>
#include <string>
#include <cstdint>

class CSVWriter {
private:
    std::ofstream file;

public:
    explicit CSVWriter(const std::string& filename);

    void writeHeader();

    void writeRow(
        std::uint64_t day,
        const Simulation& simulation
    );

    bool isOpen() const;
};

#endif
