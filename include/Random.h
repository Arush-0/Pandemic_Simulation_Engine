// Name: Arush Samanth
// Roll Number: MT26030
#ifndef RANDOM_H
#define RANDOM_H

#include <cstdint>

double deterministicRandom(
    std::uint64_t seed,
    std::uint64_t day,
    std::uint64_t cell,
    std::uint64_t stream
);

#endif