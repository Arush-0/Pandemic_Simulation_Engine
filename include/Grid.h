// Name: Arush Samanth
// Roll Number: MT26030
#ifndef GRID_H
#define GRID_H

#include <vector>
#include <cstddef>

enum class State {
    Susceptible,
    Infected,
    Recovered,
    Vaccinated,
    Dead
};

struct Cell {
    State state = State::Susceptible;
    int infectionDays = 0;
};

class Grid {
private:
    int size;
    std::vector<Cell> cells;

public:
    explicit Grid(int n);

    int getSize() const;

    Cell& at(int row, int col);
    const Cell& at(int row, int col) const;

    std::size_t totalCells() const;
};

#endif