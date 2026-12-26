#include "common/data_gen.hpp"

namespace common {
namespace {

// SplitMix64 (Steele, Lea and Flood, 2014): a small generator whose output is
// fully defined by the seed.
class SplitMix64 {
public:
    explicit SplitMix64(std::uint64_t seed) : state_(seed) {}
    std::uint64_t next() {
        std::uint64_t z = (state_ += 0x9e3779b97f4a7c15ULL);
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
        z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
        return z ^ (z >> 31);
    }

private:
    std::uint64_t state_;
};

}  // namespace

void fill_uniform(std::span<float> out, std::uint64_t seed) {
    SplitMix64 rng(seed);
    for (float& x : out) {
        // The top 24 bits give an exact float in [0, 1); map it to [-1, 1).
        const float unit = static_cast<float>(rng.next() >> 40) * 0x1.0p-24f;
        x = 2.0f * unit - 1.0f;
    }
}

void fill_uniform(std::span<std::uint8_t> out, std::uint64_t seed) {
    SplitMix64 rng(seed);
    for (std::uint8_t& x : out) x = static_cast<std::uint8_t>(rng.next() >> 56);
}

}  // namespace common
