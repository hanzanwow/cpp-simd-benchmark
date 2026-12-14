# scripts/

This folder holds the scripts that run experiments: the size sweep, the `perf` counters and the system-info record for each run.

| File | Purpose |
|---|---|
| `run_bench.sh` (planned) | Sweeps every kernel, variant and size; pins to one core with `taskset`; writes `results/<run>/bench.csv` |
| `run_perf.sh` (planned) | Runs `perf stat -e instructions:u,cycles:u` per configuration; writes `results/<run>/perf.csv` |
| `sysinfo.sh` (planned) | Records compiler, CPU and kernel version into `results/<run>/sysinfo.txt` |
| [`with-bench-lock.sh`](with-bench-lock.sh) | Holds the shared bench-host lock while a command runs; see [`docs/remote-benchmark.md`](../docs/remote-benchmark.md) |

## Sizes

The sweep crosses every cache level of the benchmark host:

| Level | Size on the host | Example sweep points |
|---|---|---|
| L1d | 32 KB per core | 16 KB |
| L2 | 512 KB per core | 256 KB |
| L3 | 16 MB shared | 8 MB |
| DRAM | | 64 MB, 256 MB |

## Running on the shared host

```bash
cmake --build build                               # build outside the lock
scripts/with-bench-lock.sh scripts/run_bench.sh   # measure inside the lock
```

- Only measurements take the lock. Builds and tests run without it, and GitHub Actions has no lock file.
- `perf` counts user space only (`:u` events), because the host sets `kernel.perf_event_paranoid=2`.
- The runner measures one configuration per process (see [`../src/README.md`](../src/README.md)), so these scripts do the looping.

**Owner:** _TBD_
