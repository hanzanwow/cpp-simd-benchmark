# scripts/

This folder holds the scripts that run experiments: the size sweep, the `perf` counters and the system-info record for each run.

| File | Purpose |
|---|---|
| `run_bench.sh` (planned) | Sweeps every kernel, variant and size, at least 10 runs each; pins to one core with `taskset`; writes `results/<run>/bench.csv` |
| `run_perf.sh` (planned) | Runs `perf stat -e instructions:u,cycles:u` per configuration; writes `results/<run>/perf.csv` |
| `sysinfo.sh` (planned) | Records compiler, CPU and kernel version into `results/<run>/sysinfo.txt` |

## Sizes

The sweep crosses every cache level of the benchmark host:

| Level | Size on the host | Example sweep points |
|---|---|---|
| L1d | 32 KB per core | 16 KB |
| L2 | 512 KB per core | 256 KB |
| L3 | 16 MB shared | 8 MB |
| DRAM | | 64 MB, 256 MB |

## Running on the benchmark host

```bash
cmake --build build
scripts/run_bench.sh
```

- Plug the laptop in, set the power profile to performance and close heavy programs first. A build or a browser running alongside competes for CPU and memory bandwidth and skews the result.
- `perf` counts user space only (`:u` events). Ubuntu blocks it for normal users by default (`kernel.perf_event_paranoid=4`); allow it once with:
  ```bash
  echo 'kernel.perf_event_paranoid = 2' | sudo tee /etc/sysctl.d/60-perf.conf
  sudo sysctl -p /etc/sysctl.d/60-perf.conf
  ```
- The runner measures one configuration per process (see [`../src/README.md`](../src/README.md)), so these scripts do the looping.
