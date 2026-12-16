# tests/

This folder holds the correctness tests. Every variant of every kernel is checked: the image kernels against the scalar output, the dot product against a `double` reference.

| File (planned) | Purpose |
|---|---|
| `test_dot.cpp` | Dot product variants |
| `test_grayscale.cpp` | Grayscale variants |
| `test_blur.cpp` | Blur variants |

Rules:

- `uint8` outputs must match the scalar output exactly, unless the kernel's README states a tolerance.
- Dot product results, the scalar one included, are compared with a sum accumulated in `double`, within a relative tolerance. FMA contraction and reordering change the rounding, and a long `float` sum loses precision by itself.
- Include sizes that are not a multiple of the SIMD width (for example 1, 7 and 1001 elements) to exercise the tail loop.

Run with `ctest --test-dir build`. The tests check results, not speed, so they run on any x86-64 machine with AVX2 + FMA.
