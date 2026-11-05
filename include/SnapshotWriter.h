// Name: Arush Samanth
// Roll Number: MT26030
#ifndef SNAPSHOT_WRITER_H
#define SNAPSHOT_WRITER_H

#include "Grid.h"

#include <string>

class SnapshotWriter
{
public:
    static bool writePPM(
        const Grid& grid,
        const std::string& filename,
        int ioLatencyMs = 0
    );
};

#endif
