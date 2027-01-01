# scripts/

This folder holds the scripts that run experiments: the size sweep, the `perf` counters and the system-info record for each run.

| File | Purpose |
|---|---|
| `run_bench.sh` | Sweeps every kernel, variant and size, at least 10 runs each; pins to one core with `taskset`; writes `results/<run>/bench.csv` |
| `run_perf.sh` | Runs `perf stat -e instructions:u,cycles:u` per configuration, with R and 2R reps so the analysis can subtract the setup; writes `results/<run>/perf.csv` |
| `sysinfo.sh` | Records compiler, CPU, kernel version, git commit (`git rev-parse HEAD`) and the power settings below into `results/<run>/sysinfo.txt` |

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
scripts/run_perf.sh     # same results folder when run on the same day
```

- Plug the laptop in and close heavy programs first. A build or a browser running alongside competes for CPU and memory bandwidth and skews the result.
- Set the CPU governor to `performance` before each session:
  ```bash
  sudo cpupower frequency-set -g performance
  ```
  On AC power, TLP already sets the platform profile to `performance`, leaves boost on and sets the energy-performance preference to `balance_performance`. TLP does not set the governor, so it stays at the kernel default, `powersave`. A reboot brings `powersave` back, and plugging in or unplugging makes TLP apply its settings again, so set the governor before each session.
- `sysinfo.sh` records what was actually in effect, from `/sys/firmware/acpi/platform_profile` and, under `/sys/devices/system/cpu/`, `cpu*/cpufreq/scaling_governor`, `cpu*/cpufreq/energy_performance_preference` and `cpufreq/boost`.
- `perf` counts user space only (`:u` events). Ubuntu blocks it for normal users by default (`kernel.perf_event_paranoid=4`); allow it once with:
  ```bash
  echo 'kernel.perf_event_paranoid = 2' | sudo tee /etc/sysctl.d/60-perf.conf
  sudo sysctl -p /etc/sysctl.d/60-perf.conf
  ```
- The runner measures one configuration per process (see [`../src/README.md`](../src/README.md)), so these scripts do the looping.
