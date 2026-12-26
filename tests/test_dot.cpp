// Correctness test for every dot-product variant that is built.
// Rules: tests/README.md. Exit code 0 means every check passed.

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <span>

#include "common/aligned_buffer.hpp"
#include "common/data_gen.hpp"
#include "kernels/dot/dot.hpp"

namespace {

using DotFn = float (*)(const float*, const float*, std::size_t);

struct Variant {
    const char* name;
    DotFn fn;
};

constexpr Variant kVariants[] = {
#ifdef SIMDBENCH_HAS_DOT_SCALAR
    {"scalar", scalar::dot},
#endif
#ifdef SIMDBENCH_HAS_DOT_AUTOVEC
    {"auto", autovec::dot},
#endif
#ifdef SIMDBENCH_HAS_DOT_AVX2
    {"avx2", avx2::dot},
#endif
#ifdef SIMDBENCH_HAS_DOT_AUTOFAST
    {"auto_fastmath", autofast::dot},
#endif
#ifdef SIMDBENCH_HAS_DOT_SCALAR_ACC4
    {"scalar_acc4", scalar_acc4::dot},
#endif
    {nullptr, nullptr},  // keeps the array non-empty before any variant exists
};

// Sizes below, at and above the 8-lane AVX2 width, so the tail loop runs.
constexpr std::size_t kSizes[] = {0, 1, 7, 8, 9, 15, 16, 31, 1001, 4096, 65537};

constexpr double kFloatUnit = 0x1.0p-24;  // u = 2^-24 for float

int g_failures = 0;

void fail(const char* variant, const char* input, std::size_t n, double got, double want,
          double bound) {
    ++g_failures;
    std::printf("  FAIL %-13s %-8s n=%-6zu got %.9g, want %.9g (allowed error %.3g)\n",
                variant, input, n, got, want, bound);
}

// Random inputs in [-1, 1): |s - d| <= 2 * n * u * sum|a_i * b_i|.
void check_random(const Variant& v, std::size_t n) {
    common::AlignedBuffer<float> a(n), b(n);
    common::fill_uniform(a.span(), 1);
    common::fill_uniform(b.span(), 2);
    double d = 0, abs_sum = 0;
    for (std::size_t i = 0; i < n; ++i) {
        const double p = double(a.data()[i]) * double(b.data()[i]);
        d += p;
        abs_sum += std::fabs(p);
    }
    const double s = v.fn(a.data(), b.data(), n);
    const double bound = 2.0 * double(n) * kFloatUnit * abs_sum;
    if (!(std::fabs(s - d) <= bound)) fail(v.name, "random", n, s, d, bound);
}

// Small integers: every product and partial sum is an exact integer below 2^24,
// so any summation order gives the exact answer. Catches a skipped or doubled element.
void check_integers(const Variant& v, std::size_t n) {
    common::AlignedBuffer<float> a(n), b(n);
    std::int64_t d = 0;
    for (std::size_t i = 0; i < n; ++i) {
        a.data()[i] = float(i % 7 + 1);
        b.data()[i] = float(i % 5 + 1);
        d += std::int64_t(i % 7 + 1) * std::int64_t(i % 5 + 1);
    }
    const double s = v.fn(a.data(), b.data(), n);
    if (s != double(d)) fail(v.name, "integer", n, s, double(d), 0.0);
}

}  // namespace

int main() {
    int checked = 0;
    for (const Variant& v : kVariants) {
        if (v.fn == nullptr) continue;
        const int before = g_failures;
        for (std::size_t n : kSizes) {
            check_random(v, n);
            check_integers(v, n);
        }
        std::printf("%-13s %s\n", v.name, g_failures == before ? "ok" : "FAILED");
        ++checked;
    }
    if (checked == 0) {
        std::printf("no dot variant is built yet: add src/kernels/dot/dot_plain.cpp\n");
        return 1;
    }
    return g_failures == 0 ? 0 : 1;
}
