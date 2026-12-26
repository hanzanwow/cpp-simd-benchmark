# src/kernels/dot/

This folder holds the **Dot Product** kernel, the sum of `a[i] * b[i]` over two `float32` vectors, in all variants.

| File (planned) | Purpose |
|---|---|
| `dot.hpp` | Declares every variant (written: `float dot(const float* a, const float* b, std::size_t n)`) |
| `dot_plain.cpp` | Plain C++, built as `scalar` and `autovec` |
| `dot_avx2.cpp` | AVX2 + FMA intrinsics |
| `dot_acc4.cpp` (optional) | Scalar with four accumulators |

Questions to explore in the report:

- GCC reports this loop as vectorized, yet under strict floating-point math it multiplies eight elements at once and still adds them one by one. Why, and what does `-ffast-math` change?
- How much of the speedup comes from SIMD width, and how much from breaking the dependency chain on a single accumulator? `dot_acc4.cpp` separates the two.
- Two loads per multiply-add: at which data size does memory bandwidth become the limit?

File naming and build flags: [`../README.md`](../README.md).
