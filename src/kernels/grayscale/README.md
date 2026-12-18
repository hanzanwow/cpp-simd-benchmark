# src/kernels/grayscale/

This folder holds the **Grayscale** kernel in all variants. It converts an RGB image to grayscale with the BT.601 weights `Y = 0.299 R + 0.587 G + 0.114 B`.

| File (planned) | Purpose |
|---|---|
| `grayscale.hpp` | Declares every variant |
| `grayscale_plain.cpp` | Plain C++, built as `scalar` and `autovec` |
| `grayscale_avx2.cpp` | AVX2 intrinsics |

Tolerance: a variant may differ from the scalar output by at most 1 per pixel, because the variants may round differently.

Questions to explore in the report:

- The pixels are stored interleaved (`RGBRGB...`). How do you get the R, G and B values into separate SIMD lanes, and what does that cost?
- Floating-point weights or fixed-point integers: which is faster, and do the results match the scalar output exactly?

File naming and build flags: [`../README.md`](../README.md).
