# SIMD and AVX2

## SISD vs SIMD
SIMD stands for single instruction, multiple data. To understand it, we should first learn about SISD (single instruction, single data), which is how a normal CPU instruction works: one instruction handles one piece of data.

That works on a small scale, but on a larger scale there are too many iterations to be optimal. For example, 1,000 numbers take about 1,000 add instructions with SISD, but ideally about 125 with AVX2, because one instruction handles 8.

This is why we group similar data together as a vector and run it through a single instruction: more data per instruction means fewer iterations. Therefore: single instruction, multiple data.

## Data-level parallelism
Data-level parallelism means applying the same operation to many pieces of data at once. For example:

```
c[0] = a[0] + b[0]
c[1] = a[1] + b[1]
c[2] = a[2] + b[2]
```

Each piece of data is independent: it is all addition, and c[1] does not need c[0] to finish, so they can be computed at the same time, in parallel.

## AVX2: registers and lanes
A register is a tiny storage slot inside the CPU. The CPU can only calculate on numbers sitting in registers, so every number is loaded from memory into a register first, calculated on, and then written back.

AVX2 is a set of extra instructions that also makes the registers wider. It was first supported by Intel's Haswell processors, which shipped in 2013 ([Wikipedia: AVX](https://en.wikipedia.org/wiki/Advanced_Vector_Extensions), [Wikipedia: Haswell](https://en.wikipedia.org/wiki/Haswell_(microarchitecture))). The registers are called YMM registers. They are 256 bits wide, so one holds eight 32-bit floats ([Wikipedia: AVX](https://en.wikipedia.org/wiki/Advanced_Vector_Extensions)).

```
Normal register:   [ 5 ]
AVX2 register:     [ 5 | 2 | 9 | 1 | 7 | 3 | 8 | 4 ]
                     ^ each slot is a "lane"
```

## FMA
FMA (fused multiply-add) groups a multiplication and an addition into one instruction instead of two: `a × b + c`. A dot product is a long chain of multiply-then-add, so it fits FMA well.

FMA arrived in the same Haswell processors as AVX2, but it is a separate extension ([Wikipedia: AVX](https://en.wikipedia.org/wiki/Advanced_Vector_Extensions)).

## Sources
- Intel Intrinsics Guide (AVX2 and FMA instructions): https://www.intel.com/content/www/us/en/docs/intrinsics-guide/index.html#avxnewtechs=AVX2
- Wikipedia, Advanced Vector Extensions (AVX2 year, YMM registers, FMA): https://en.wikipedia.org/wiki/Advanced_Vector_Extensions
- Wikipedia, Haswell (microarchitecture): https://en.wikipedia.org/wiki/Haswell_(microarchitecture)
