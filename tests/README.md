# tests/

This folder holds the correctness tests. Every variant of every kernel is checked: the image kernels against the scalar output, the dot product against a `double` reference.

| File (planned) | Purpose |
|---|---|
| `test_dot.cpp` | Dot product variants |
| `test_grayscale.cpp` | Grayscale variants |
| `test_blur.cpp` | Blur variants |

Rules:

- `uint8` outputs must match the scalar output exactly, unless the kernel's README states a tolerance.
- Dot product results, the scalar one included, are compared with a sum accumulated in `double`. FMA contraction and reordering change the rounding, and a long `float` sum loses precision by itself. The check is
  `|s − d| ≤ 2 · n · u · Σ|aᵢ·bᵢ|`, where `s` is the variant's result, `d` the `double` sum, `n` the element count and `u = 2⁻²⁴` for `float`. `n · u · Σ|aᵢ·bᵢ|` bounds the rounding error of any summation order; the factor 2 is margin.
- Scale the error by `Σ|aᵢ·bᵢ|`, not by `|d|`. With inputs of both signs the sum can cancel to almost zero while the rounding error stays the same size, so a check against `|d|` fails on correct code: 49 of 2000 random inputs failed a 10⁻⁵ relative check at n = 1001, while the scaled bound held for all 2000, in both sequential and 8-lane FMA order.
- Keep the test sizes small. The bound grows with `n`, and at a million elements it is too loose to notice a skipped element.
- For a kernel with a ±1 tolerance, also print how many outputs differ. A variant that truncates instead of rounding still passes ±1, and the count is what shows it.
- Include sizes that are not a multiple of the SIMD width (for example 1, 7 and 1001 elements) to exercise the tail loop.

Run with `ctest --test-dir build`. The tests check results, not speed, so they run on any x86-64 machine with AVX2 + FMA.
