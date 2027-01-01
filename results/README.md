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

`perf.csv` columns: `kernel, variant, bytes, reps, instructions, cycles`. Each configuration has a row with R reps and one with 2R; their difference is the cost of R kernel calls without the setup, so instructions per element is `(instr(2R) − instr(R)) / (R · elements)`.

Each configuration is run at least 10 times and gets one row per run. The analysis reports the mean and the standard deviation, as the assignment asks (slide 7), and lists the median beside them. It never reports a single run.

- Commit the runs that the report uses.
- Put trial runs in `results/scratch/`; git ignores it.
