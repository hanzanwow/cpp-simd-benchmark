# src/common/

This folder holds helpers shared by the benchmark runner and the tests.

| File (planned) | Purpose |
|---|---|
| `timer.hpp` | Wall-clock timing with `std::chrono::steady_clock` |
| `aligned_buffer.hpp` | 32-byte aligned allocation, so AVX2 loads start on a boundary |
| `data_gen.hpp`, `data_gen.cpp` | Deterministic input generator with a fixed seed |
| `csv.hpp`, `csv.cpp` | CSV row output |

Kernels take raw pointers and sizes, and do not call these helpers from their hot loops; see the rules in [`../kernels/README.md`](../kernels/README.md).

**Owner:** _TBD_
