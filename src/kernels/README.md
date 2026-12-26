# src/kernels/

This folder holds the three kernels. Each kernel has its own folder.

| Folder | Kernel | Data (proposed) |
|---|---|---|
| [`dot/`](dot/) | Dot product of two vectors | `float32` |
| [`grayscale/`](grayscale/) | RGB to grayscale, BT.601 weights (0.299, 0.587, 0.114) | `uint8` RGB in, `uint8` out |
| [`blur/`](blur/) | 3×3 box blur | `uint8` grayscale (one channel) |

## Files in a kernel folder

Using `dot/` as the example:

| File | Role |
|---|---|
| `dot.hpp` | Declares every variant |
| `dot_plain.cpp` | Plain C++. The build compiles it twice: as `scalar` and as `autovec` |
| `dot_avx2.cpp` | AVX2 + FMA intrinsics |

## Variant build rules

The build picks the flags from the file name. Every kernel source gets the common flags
`-std=c++23 -O3 -Wall -Wextra -Wpedantic -Wshadow`, plus:

| Source | Variant | Extra flags | Namespace |
|---|---|---|---|
| `<k>_plain.cpp` | scalar | `-fno-tree-vectorize` | `scalar` |
| `<k>_plain.cpp` | auto | `-mavx2 -mfma` | `autovec` |
| `<k>_avx2.cpp` | avx2 | `-mavx2 -mfma` | `avx2` |
| `<k>_plain.cpp` | auto_fastmath (optional) | `-mavx2 -mfma -ffast-math` | `autofast` |
| `<k>_acc4.cpp` | scalar_acc4 (optional) | `-fno-tree-vectorize` | `scalar_acc4` |

The build passes the namespace as `-DVARIANT_NS=<namespace>`. A `<k>_plain.cpp` wraps its code in `namespace VARIANT_NS { ... }`, so compiling it twice gives two separate functions. (`auto` is a C++ keyword, hence `autovec`.)

The build adds a variant only once its source file exists, so a kernel can be written one file at a time; the next `cmake --build` picks up a new file. Each variant is its own target, `<k>_<namespace>` (for example `dot_scalar`), and gives the runner and the tests the define `SIMDBENCH_HAS_<K>_<NAMESPACE>` (for example `SIMDBENCH_HAS_DOT_AVX2`), so they can skip a variant that does not exist yet with `#ifdef`. The rules live in `simdbench_add_variant()` and the variant table below it, in [`CMakeLists.txt`](../../CMakeLists.txt).

Why these rules:

- **One source for scalar and auto.** The two variants then differ only in compiler flags. Those flags do more than switch on the vectorizer: `-mavx2 -mfma` also let GCC fuse `a * b + c` into an FMA and use three-operand AVX instructions in loops it does not vectorize. In a quick test, the float grayscale loop built with `-mavx2 -mfma` but without vectorization ran 1.18× faster than plain scalar (1.43 → 1.21 ns per pixel) and rounded a few pixels differently. Auto versus scalar therefore measures the vectorizer plus AVX2/FMA code generation; read the disassembly before crediting all of it to SIMD.
- **`-fno-tree-vectorize` on scalar.** GCC already vectorizes loops at `-O2` and `-O3`. Without this flag the "scalar" baseline is secretly SIMD.
- **`-mavx2 -mfma` on intrinsics.** Without them GCC rejects AVX2 intrinsics with "target specific option mismatch".

## Rules for kernel code

- A kernel takes raw pointers and sizes. The caller allocates the buffers, aligned to 32 bytes.
- Keep each hot loop self-contained: it uses code from its own file and `<immintrin.h>` only. An inline function or template from a shared header is compiled once per variant with that variant's flags, and the linker keeps only one copy. The scalar variant could then end up calling code built with `-mavx2`.
- Check the generated code with `objdump -d --no-show-raw-insn`. In the scalar object the hot loop should use scalar instructions (`mulss`, `addss`), not packed ones (`mulps`, `vfmadd231ps`).
