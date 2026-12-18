# analysis/

This folder holds the scripts that turn results into figures for the report and slides.

| File (planned) | Purpose |
|---|---|
| `plot.py` | Reads `results/<run>/*.csv` and writes figures to `results/<run>/figures/` |

Planned figures:

- Speedup over scalar against data size, one line per variant, for each kernel
- GB/s against data size, with the bandwidth probe as the ceiling
- Instructions per element from `perf.csv`

Every figure names its axes with units and marks the L1, L2 and L3 sizes, where the trend is expected to change. Points show the median of the repeated runs, with error bars for the standard deviation.

Python dependencies are listed in `requirements.txt` at the repository root (planned):

```bash
python3 -m venv .venv && . .venv/bin/activate
pip install -r requirements.txt
python3 analysis/plot.py results/<run>
```
