// Name: Arush Samanth
// Roll Number: MT26030
#include "SnapshotWriter.h"

#include <chrono>
#include <fstream>
#include <thread>

bool SnapshotWriter::writePPM(
    const Grid& grid,
    const std::string& filename,
    int ioLatencyMs
)
{
    if (ioLatencyMs > 0)
    {
        std::this_thread::sleep_for(
            std::chrono::milliseconds(ioLatencyMs)
        );
    }

    std::ofstream file(filename);

    if (!file.is_open())
    {
        return false;
    }

    const int size = grid.getSize();

    // PPM P3 format: width, height, maximum colour value.
    file << "P3\n";
    file << size << " " << size << "\n";
    file << "255\n";

    for (int row = 0; row < size; ++row)
    {
        for (int col = 0; col < size; ++col)
        {
            const Cell& cell = grid.at(row, col);

            int red = 255;
            int green = 255;
            int blue = 255;

            switch (cell.state)
            {
                case State::Susceptible:
                    red = 255; green = 255; blue = 255;
                    break;

                case State::Infected:
                    red = 255; green = 0; blue = 0;
                    break;

                case State::Recovered:
                    red = 0; green = 200; blue = 0;
                    break;

                case State::Vaccinated:
                    red = 0; green = 100; blue = 255;
                    break;

                case State::Dead:
                    red = 0; green = 0; blue = 0;
                    break;
            }

            file << red << " " << green << " " << blue << "  ";
        }

        file << "\n";
    }

    file.close();
    return !file.fail();
}
