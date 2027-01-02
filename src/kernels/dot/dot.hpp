#pragma once

#include <cstddef>
// Returns the dot product of a and b: the sum of a[i] * b[i].
// a and b must be 32-byte aligned. n is the number of elements, not bytes.
// Every variant has the same signature.

namespace scalar {
// Function that return dot product of two vector array.
float dot(const float *a, const float *b, std::size_t n);
} // namespace scalar

namespace autovec {
float dot(const float *a, const float *b, std::size_t n);

} // namespace autovec

namespace avx2 {
float dot(const float *a, const float *b, std::size_t n);

}
