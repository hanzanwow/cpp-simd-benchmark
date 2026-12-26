// CSV output for the runner. The columns are the ones listed in results/README.md.
#pragma once

#include <cstddef>
#include <iosfwd>
#include <string>

namespace common {

struct BenchRow {
    std::string kernel;
    std::string variant;
    std::size_t bytes = 0;
    std::size_t reps = 0;
    double seconds = 0;         // total time of the timed reps
    double ns_per_element = 0;  // seconds / (reps * elements), in ns
    double gb_per_s = 0;        // bytes * reps / seconds, in 10^9 bytes per second
    double checksum = 0;        // result of the last call, to check that runs agree
};

void write_header(std::ostream& out);
void write_row(std::ostream& out, const BenchRow& row);

}  // namespace common
