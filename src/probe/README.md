# src/probe/

This folder holds the memory-bandwidth probe. It measures the read bandwidth a single core reaches at each data size (L1, L2, L3, DRAM). That bandwidth is the ceiling the kernels are compared against in the roofline plot.

| File (planned) | Purpose |
|---|---|
| `bandwidth_read.cpp` | Streams through a buffer with AVX2 loads and reports GB/s |

The probe runs through the same runner and scripts as the kernels, so its results land in the same CSV.

The build compiles it like an `avx2` kernel variant: the common kernel flags plus `-mavx2 -mfma` (see [`../kernels/README.md`](../kernels/README.md)). Once `bandwidth_read.cpp` exists, the runner gets the define `SIMDBENCH_HAS_PROBE_AVX2`.
