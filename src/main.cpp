// simdbench: measures one kernel, one variant and one data size per process.
//
//   simdbench --kernel dot --variant avx2 --bytes 33554432 --reps 200
//   simdbench --list      # the kernel/variant pairs this build contains
//   simdbench --header    # the CSV header line
//
// --bytes is the size of the kernel's input in bytes; for dot that is both
// vectors together, so n = bytes / 8. The runner calls the kernel once untimed
// as a warm-up, then times --reps calls and prints one CSV row (columns in
// results/README.md). Loops over sizes and variants live in scripts/.

#include <charconv>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

#include "common/aligned_buffer.hpp"
#include "common/csv.hpp"
#include "common/data_gen.hpp"
#include "common/timer.hpp"
#include "kernels/dot/dot.hpp"

namespace {

struct Config {
    std::string kernel;
    std::string variant;
    std::size_t bytes = 0;
    std::size_t reps = 0;
    std::uint64_t seed = common::kDefaultSeed;
};

// One entry per built kernel variant. run() measures it and fills the row.
struct Entry {
    const char* kernel;
    const char* variant;
    bool (*run)(const Config&, common::BenchRow&);
};

// ---- dot ----------------------------------------------------------------------
using DotFn = float (*)(const float*, const float*, std::size_t);

// Keeps each result observable, so the compiler cannot drop the timed calls.
volatile float g_sink;

bool measure_dot(DotFn fn, const Config& cfg, common::BenchRow& row) {
    const std::size_t n = cfg.bytes / (2 * sizeof(float));
    if (n == 0) {
        std::fprintf(stderr, "--bytes must be at least %zu for dot\n", 2 * sizeof(float));
        return false;
    }
    common::AlignedBuffer<float> a(n), b(n);
    common::fill_uniform(a.span(), cfg.seed);
    common::fill_uniform(b.span(), cfg.seed + 1);

    float result = fn(a.data(), b.data(), n);  // warm-up: page faults, caches, clocks
    g_sink = result;

    common::Timer timer;
    timer.start();
    for (std::size_t r = 0; r < cfg.reps; ++r) {
        result = fn(a.data(), b.data(), n);
        g_sink = result;
    }
    const double s = timer.seconds();

    row.bytes = n * 2 * sizeof(float);
    row.seconds = s;
    row.ns_per_element = s * 1e9 / (double(cfg.reps) * double(n));
    row.gb_per_s = double(row.bytes) * double(cfg.reps) / s / 1e9;
    row.checksum = result;
    return true;
}

template <DotFn Fn>
bool run_dot(const Config& cfg, common::BenchRow& row) { return measure_dot(Fn, cfg, row); }

const std::vector<Entry>& entries() {
    static const std::vector<Entry> list = {
#ifdef SIMDBENCH_HAS_DOT_SCALAR
        {"dot", "scalar", run_dot<scalar::dot>},
#endif
#ifdef SIMDBENCH_HAS_DOT_AUTOVEC
        {"dot", "auto", run_dot<autovec::dot>},
#endif
#ifdef SIMDBENCH_HAS_DOT_AVX2
        {"dot", "avx2", run_dot<avx2::dot>},
#endif
#ifdef SIMDBENCH_HAS_DOT_AUTOFAST
        {"dot", "auto_fastmath", run_dot<autofast::dot>},
#endif
#ifdef SIMDBENCH_HAS_DOT_SCALAR_ACC4
        {"dot", "scalar_acc4", run_dot<scalar_acc4::dot>},
#endif
    };
    return list;
}

// ---- command line -------------------------------------------------------------
bool parse_size(std::string_view text, std::size_t& out) {
    const char* end = text.data() + text.size();
    auto [p, ec] = std::from_chars(text.data(), end, out);
    return ec == std::errc() && p == end;
}

int usage() {
    std::fprintf(stderr,
                 "usage: simdbench --kernel K --variant V --bytes N --reps R [--seed S]\n"
                 "       simdbench --list | --header\n");
    return 2;
}

}  // namespace

int main(int argc, char** argv) {
    Config cfg;
    for (int i = 1; i < argc; ++i) {
        const std::string_view arg = argv[i];
        if (arg == "--list") {
            for (const Entry& e : entries()) std::printf("%s %s\n", e.kernel, e.variant);
            return 0;
        }
        if (arg == "--header") {
            common::write_header(std::cout);
            return 0;
        }
        if (i + 1 >= argc) return usage();
        const std::string_view value = argv[++i];
        std::size_t number = 0;
        if (arg == "--kernel") {
            cfg.kernel = value;
        } else if (arg == "--variant") {
            cfg.variant = value;
        } else if (arg == "--bytes" && parse_size(value, number)) {
            cfg.bytes = number;
        } else if (arg == "--reps" && parse_size(value, number)) {
            cfg.reps = number;
        } else if (arg == "--seed" && parse_size(value, number)) {
            cfg.seed = number;
        } else {
            return usage();
        }
    }
    if (cfg.kernel.empty() || cfg.variant.empty() || cfg.bytes == 0 || cfg.reps == 0)
        return usage();

    for (const Entry& e : entries()) {
        if (cfg.kernel != e.kernel || cfg.variant != e.variant) continue;
        common::BenchRow row;
        row.kernel = e.kernel;
        row.variant = e.variant;
        row.reps = cfg.reps;
        if (!e.run(cfg, row)) return 1;
        common::write_row(std::cout, row);
        return 0;
    }
    std::fprintf(stderr, "%s/%s is not in this build; `simdbench --list` shows what is\n",
                 cfg.kernel.c_str(), cfg.variant.c_str());
    return 3;
}
