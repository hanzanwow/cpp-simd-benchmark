# results/

This folder holds measured results, one folder per run:

```
results/<YYYY-MM-DD>_<host>/
├── bench.csv      timings, from scripts/run_bench.sh
├── perf.csv       instruction and cycle counts, from scripts/run_perf.sh
├── sysinfo.txt    compiler, CPU and kernel version, from scripts/sysinfo.sh
└── figures/       plots, from analysis/plot.py
```

`bench.csv` columns (proposed): `kernel, variant, bytes, reps, seconds, ns_per_element, gb_per_s, checksum`.

- Commit the runs that the report uses.
- Put trial runs in `results/scratch/`; git ignores it.
