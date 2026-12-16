# src/

This folder holds the C++ sources of the benchmark.

| Path | Purpose |
|---|---|
| `main.cpp` (planned) | The benchmark runner; builds to `simdbench` |
| [`common/`](common/) | Helpers shared by the runner and the tests |
| [`kernels/`](kernels/) | The three kernels and their variant build rules |
| [`probe/`](probe/) | Memory-bandwidth probe |

## Runner contract

One process measures one configuration:

```bash
simdbench --kernel dot --variant avx2 --bytes 33554432 --reps 200
```

It runs the kernel once untimed as a warm-up, then times `--reps` calls. It prints one CSV row to stdout; the columns are listed in [`results/README.md`](../results/README.md).

`perf stat` counts the whole process, so a process that measured several configurations would mix their counts together. Loops over sizes and variants belong in [`scripts/`](../scripts/).
