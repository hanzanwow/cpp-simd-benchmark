#include "common/csv.hpp"

#include <format>
#include <ostream>

namespace common {

void write_header(std::ostream& out) {
    out << "kernel,variant,bytes,reps,seconds,ns_per_element,gb_per_s,checksum\n";
}

void write_row(std::ostream& out, const BenchRow& r) {
    // {:.9g} keeps nine significant digits, enough to round-trip a float checksum.
    out << std::format("{},{},{},{},{:.9g},{:.6g},{:.6g},{:.9g}\n",
                       r.kernel, r.variant, r.bytes, r.reps,
                       r.seconds, r.ns_per_element, r.gb_per_s, r.checksum);
}

}  // namespace common
