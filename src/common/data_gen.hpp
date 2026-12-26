// Deterministic input generator. The same seed gives the same data on every
// machine and compiler, because it uses its own generator (SplitMix64) instead
// of std::uniform_*_distribution, whose output the C++ standard leaves open.
#pragma once

#include <cstdint>
#include <span>

namespace common {

inline constexpr std::uint64_t kDefaultSeed = 202;

// Uniform floats in [-1, 1).
void fill_uniform(std::span<float> out, std::uint64_t seed = kDefaultSeed);

// Uniform bytes in [0, 255].
void fill_uniform(std::span<std::uint8_t> out, std::uint64_t seed = kDefaultSeed);

}  // namespace common
