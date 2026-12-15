# cpp-simd-benchmark

Speeding up computation with SIMD instructions (data-level parallelism). CPE-202 project, topic #13.

We implement three kernels, **Dot Product**, **Grayscale** and **Image Blur**, in three variants each:

| Variant | What it is |
|---|---|
| Scalar | Plain C++ with vectorization turned off (`-fno-tree-vectorize`) |
| Auto | The same source, auto-vectorized by GCC (`-O3 -mavx2 -mfma`) |
| AVX2 | Hand-written AVX2 + FMA intrinsics |

We compare them on speedup, instruction count and memory bandwidth, sweeping the data size from L1 cache out to DRAM.

> **Status:** week 1, folder structure only. Each folder's `README.md` says what will go there.

## Team

| Member | GitHub | Role | Folders |
|---|---|---|---|
| ภัทรดนัย อะมาซึสึมิ | [@hanzanwow](https://github.com/hanzanwow) | Code and scripts | `src/`, `scripts/`, `CMakeLists.txt` |
| ชัยอนันต์ นวลกำแหง | [@forza2006](https://github.com/forza2006) | Research and data collection | `docs/research/`, `data/`, `results/` |
| ภูเมธ ธนธราวราดล | [@ryuji11120-netizen](https://github.com/ryuji11120-netizen) | Tests, data analysis and report | `tests/`, `analysis/`, `docs/report/` |

The proposal and slides are shared work. This table is the only place that records who is responsible for which folder.

## Repository layout

| Folder | Purpose |
|---|---|
| [`src/`](src/) | C++ sources: the benchmark runner and everything it links |
| [`src/common/`](src/common/) | Shared helpers: timer, aligned buffers, input generator, CSV output |
| [`src/kernels/`](src/kernels/) | The three kernels, one folder each, plus the variant build rules |
| [`src/probe/`](src/probe/) | Memory-bandwidth probe, the ceiling for the roofline plot |
| [`tests/`](tests/) | Correctness tests: every variant checked against the scalar result |
| [`scripts/`](scripts/) | Run the benchmark sweep, collect `perf` counters, record system info |
| [`data/`](data/) | How inputs are generated, and small sample images for the demo |
| [`results/`](results/) | Measured results, one folder per run |
| [`analysis/`](analysis/) | Plot scripts that turn results into figures |
| [`docs/`](docs/) | Research notes, proposal, report and slides |

## Benchmark host

| | |
|---|---|
| CPU | AMD Ryzen 9 5900HX (Zen 3): L1d 32 KB and L2 512 KB per core, L3 16 MB shared |
| ISA | x86-64 with AVX2 + FMA (no AVX-512) |
| OS | Ubuntu 26.04.1, Linux 7.0 |
| Compiler | GCC 15.2 (`g++-15`), C++23 |
| Build | CMake |

Every run also records its own compiler, CPU and kernel version; see [`scripts/`](scripts/).

## Build and run (planned)

```bash
cmake -B build
cmake --build build
ctest --test-dir build                            # correctness tests, no lock needed
scripts/with-bench-lock.sh scripts/run_bench.sh   # measurements on the shared bench host
```

Measurements on the shared host take a lock so that only one person measures at a time. [`docs/remote-benchmark.md`](docs/remote-benchmark.md) explains how members run benchmarks on the shared host over SSH.

## Workflow

`main` changes only through pull requests.

1. **Branch** from an up-to-date `main`. Name it `<area>/<short-name>`, for example `kernel/dot-avx2`, `build/cmake` or `docs/proposal`:
   ```bash
   git switch main && git pull
   git switch -c kernel/dot-avx2
   ```
2. **Commit** in small steps on the branch, then push it:
   ```bash
   git push -u origin kernel/dot-avx2
   ```
3. **Open a pull request** into `main`. Claude reviews it automatically ([`claude-code-review.yml`](.github/workflows/claude-code-review.yml)). Mention `@claude` in a comment to ask it something.
4. **Review.** A teammate reads the PR and comments. Answer each comment with a new commit on the same branch, and the PR updates itself.
5. **Merge** with **Create a merge commit** or **Rebase and merge**. Avoid squash: it folds everyone's commits into one, and grading counts each member's commits. Delete the branch after merging.

## Milestones

| Date | Milestone |
|---|---|
| 15 Dec 2026 | Proposal |
| 22 and 29 Dec 2026 | Progress checks, with first baseline results |
| 5 Jan 2027 | Final code, README and report |
| 12, 19 or 26 Jan 2027 | Presentation |

## License

[MIT](LICENSE)
