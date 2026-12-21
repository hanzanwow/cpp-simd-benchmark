# tests/

This folder holds the correctness tests. Every variant of every kernel is checked: the image kernels against the scalar output, the dot product against a `double` reference.

| File (planned) | Purpose |
|---|---|
| `test_dot.cpp` | Dot product variants |
| `test_grayscale.cpp` | Grayscale variants |
| `test_blur.cpp` | Blur variants |

Rules:

- Each `test_<kernel>.cpp` is a plain program with its own `main()`. It returns 0 when every check passes and non-zero otherwise. Once the file exists, the build registers it with CTest; no test framework is needed.
- Guard each variant with `#ifdef SIMDBENCH_HAS_<KERNEL>_<NAMESPACE>`, so the test builds before every variant is written. Use the namespace from the table in [`../src/kernels/README.md`](../src/kernels/README.md), not the variant name: `auto` is `AUTOVEC`. For the dot product the defines are `SIMDBENCH_HAS_DOT_SCALAR`, `SIMDBENCH_HAS_DOT_AUTOVEC`, `SIMDBENCH_HAS_DOT_AVX2`, `SIMDBENCH_HAS_DOT_AUTOFAST` and `SIMDBENCH_HAS_DOT_SCALAR_ACC4`.
- A misspelled define skips its variant without any error. Print the name of each variant you check, so a missing one shows in the output, and fail if none was checked.
- Report a failed check with your own code, not `assert()`. A build with `CMAKE_BUILD_TYPE=Release` defines `NDEBUG`, which removes every `assert()`.
- `uint8` outputs must match the scalar output exactly, unless the kernel's README states a tolerance.
- Dot product results, the scalar one included, are compared with a sum accumulated in `double`, within a relative tolerance. FMA contraction and reordering change the rounding, and a long `float` sum loses precision by itself.
- Include sizes that are not a multiple of the SIMD width (for example 1, 7 and 1001 elements) to exercise the tail loop.

Run with `ctest --test-dir build --output-on-failure`; without the flag, CTest hides what a failing test printed. The tests check results, not speed, so they run on any x86-64 machine with AVX2 + FMA.
