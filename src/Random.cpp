// Name: Arush Samanth
// Roll Number: MT26030
#include "Random.h"

#include <cstdint>

static std::uint64_t mix(std::uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

double deterministicRandom(
    std::uint64_t seed,
    std::uint64_t day,
    std::uint64_t cell,
    std::uint64_t stream
) {
    std::uint64_t value = mix(seed);
    value = mix(value ^ day);
    value = mix(value ^ cell);
    value = mix(value ^ stream);

    return static_cast<double>(value >> 11) *
           (1.0 / 9007199254740992.0);
}