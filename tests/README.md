# tests/

This folder holds the correctness tests. Every variant of every kernel is checked against its scalar result.

| File (planned) | Purpose |
|---|---|
| `test_dot.cpp` | Dot product variants |
| `test_grayscale.cpp` | Grayscale variants |
| `test_blur.cpp` | Blur variants |

Rules:

- `uint8` outputs must match the scalar output exactly, unless the kernel's README states a tolerance.
- `float` outputs are compared with a relative tolerance. FMA contraction and reordering of the sum change the rounding.
- Include sizes that are not a multiple of the SIMD width (for example 1, 7 and 1001 elements) to exercise the tail loop.

Run with `ctest --test-dir build`. The tests check results, not speed, so they run on any x86-64 machine with AVX2 + FMA.
