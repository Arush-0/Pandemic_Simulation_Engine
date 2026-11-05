// Name: Arush Samanth
// Roll Number: MT26030
#include "Grid.h"

#include <stdexcept>

Grid::Grid(int n) : size(n) {
    if (n <= 0) {
        throw std::invalid_argument("Grid size must be positive");
    }

    cells.resize(static_cast<std::size_t>(n) * n);
}

int Grid::getSize() const {
    return size;
}

Cell& Grid::at(int row, int col) {
    if (row < 0 || row >= size || col < 0 || col >= size) {
        throw std::out_of_range("Grid coordinates out of range");
    }

    return cells[static_cast<std::size_t>(row) * size + col];
}

const Cell& Grid::at(int row, int col) const {
    if (row < 0 || row >= size || col < 0 || col >= size) {
        throw std::out_of_range("Grid coordinates out of range");
    }

    return cells[static_cast<std::size_t>(row) * size + col];
}

std::size_t Grid::totalCells() const {
    return cells.size();
}