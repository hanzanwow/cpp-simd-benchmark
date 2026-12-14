# src/kernels/blur/

This folder holds the **Image Blur** kernel in all variants: a 3×3 box blur, where each output pixel is the average of its 3×3 neighbourhood.

**Owner:** _TBD (name, GitHub)_

| File (planned) | Purpose |
|---|---|
| `blur.hpp` | Declares every variant |
| `blur_plain.cpp` | Plain C++, built as `scalar` and `autovec` |
| `blur_avx2.cpp` | AVX2 intrinsics |

Questions to explore in the report:

- How are the border pixels handled, and do all variants treat them the same way?
- `uint8` sums of nine pixels overflow 8 bits. Which wider type do the lanes use?
- Each input pixel is read nine times. How much of that reuse stays in cache as the image grows?

File naming and build flags: [`../README.md`](../README.md).
