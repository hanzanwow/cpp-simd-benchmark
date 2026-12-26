// Dot product: returns the sum of a[i] * b[i] for i in [0, n).
//
// One declaration per variant. Each namespace matches a row of the variant
// table in src/kernels/README.md; a variant exists only once its source file
// does, and then the build defines SIMDBENCH_HAS_DOT_<NAMESPACE>.
//
// Contract for every variant:
//   - a and b point to n floats each and are 32-byte aligned (the caller
//     allocates them with common/aligned_buffer.hpp);
//   - n may be any value, including 0 and sizes that are not a multiple of 8;
//   - a and b are only read.
#pragma once

#include <cstddef>

namespace scalar      { float dot(const float* a, const float* b, std::size_t n); }
namespace autovec     { float dot(const float* a, const float* b, std::size_t n); }
namespace avx2        { float dot(const float* a, const float* b, std::size_t n); }
namespace autofast    { float dot(const float* a, const float* b, std::size_t n); }
namespace scalar_acc4 { float dot(const float* a, const float* b, std::size_t n); }
