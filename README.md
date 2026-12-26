# cpp-simd-benchmark

Speeding up computation with SIMD instructions (data-level parallelism). CPE-202 project, topic #13.

We implement three kernels, **Dot Product**, **Grayscale** and **Image Blur**, in three variants each:

| Variant | What it is |
|---|---|
| Scalar | Plain C++ with vectorization turned off (`-fno-tree-vectorize`) |
| Auto | The same source, auto-vectorized by GCC (`-O3 -mavx2 -mfma`) |
| AVX2 | Hand-written AVX2 + FMA intrinsics |

We compare them on speedup, instruction count and memory bandwidth, sweeping the data size from L1 cache out to DRAM.

> **Status:** the CMake build, the runner, the shared helpers, the dot-product test and the sweep script are in place; the kernels are not written yet. Each folder's `README.md` says what will go there.

## Team

| Member | GitHub | Role | Folders |
|---|---|---|---|
| ภัทรดนัย อะมาซึสึมิ | [@hanzanwow](https://github.com/hanzanwow) | Code and scripts | `src/`, `scripts/`, `CMakeLists.txt` |
| ชัยอนันต์ นวลกำแหง | [@forza2006](https://github.com/forza2006) | Research and data collection | `docs/research/`, `data/`, `results/` |
| ภูเมธ ธนธราวราดล | [@ryuji11120-netizen](https://github.com/ryuji11120-netizen) | Tests, data analysis and report | `tests/`, `analysis/`, `docs/report/` |

The proposal and slides are shared work. [`.github/CODEOWNERS`](.github/CODEOWNERS) mirrors this table so that GitHub asks the right person for a review; change both together.

## Repository layout

| Folder | Purpose |
|---|---|
| [`src/`](src/) | C++ sources: the benchmark runner and everything it links |
| [`src/common/`](src/common/) | Shared helpers: timer, aligned buffers, input generator, CSV output |
| [`src/kernels/`](src/kernels/) | The three kernels, one folder each, plus the variant build rules |
| [`src/probe/`](src/probe/) | Memory-bandwidth probe, the ceiling on the GB/s plot |
| [`tests/`](tests/) | Correctness tests for every variant |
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

Every number in the report is measured on this machine, so that variants differ only in their code. Other computers are for building and testing: their caches and memory differ, and GitHub Actions runners share their CPU with other jobs.

Every run also records its own compiler, CPU and kernel version; see [`scripts/`](scripts/).

## Build and run

```bash
cmake -B build
cmake --build build
ctest --test-dir build --output-on-failure   # correctness tests, on any x86-64 machine with AVX2 + FMA
scripts/run_bench.sh                         # measurements, on the benchmark host
```

The build needs GCC 15. If `c++` on your machine is another compiler, configure with `cmake -B build -DCMAKE_CXX_COMPILER=g++-15`. A source file added later, for example after `git pull`, is picked up by the next `cmake --build`.

### On Windows

Use WSL2 with Ubuntu 26.04, which ships the same GCC 15.2 as the benchmark host.

1. In PowerShell, run `wsl --install Ubuntu-26.04`. If the name is rejected, `wsl --list --online` shows the available ones.
2. In Ubuntu, install the tools: `sudo apt update && sudo apt install git g++ cmake python3-venv`. Ubuntu ships `venv` separately from Python, and the plot scripts need it.
3. Check the CPU: `grep -owE 'avx2|fma' /proc/cpuinfo | sort -u` must print both `avx2` and `fma`.
4. Clone into the Linux home folder (`~`). Builds under `/mnt/c` are much slower.

Instruction counts come from the benchmark host, like the timings. WSL2 on x86-64 turns on hardware performance counters by default (`wsl2.hardwarePerformanceCounters`), but this repository has not tested `perf` there.

## Workflow

`main` changes only through pull requests.

Before your first commit on a computer, set your name and the email linked to your GitHub account. GitHub credits a commit to you only when the email matches:

```bash
git config --global user.name  "Your Name"
git config --global user.email "you@example.com"
```

1. **Branch** from an up-to-date `main`. Name it `<area>/<short-name>`, for example `kernel/dot-avx2`, `build/cmake` or `docs/proposal`:
   ```bash
   git switch main && git pull
   git switch -c kernel/dot-avx2
   ```
2. **Commit** in small steps on the branch, then push it:
   ```bash
   git push -u origin kernel/dot-avx2
   ```
3. **Open a pull request** into `main`. Claude reviews it automatically ([`claude-code-review.yml`](.github/workflows/claude-code-review.yml)). Mentioning `@claude` in a comment does not work on an open pull request yet: the action rejects this repository's SHA-256 commit IDs with "Unexpected head SHA" ([anthropics/claude-code-action#2145](https://github.com/anthropics/claude-code-action/issues/2145)).
4. **Review.** A teammate reads the PR and comments. Answer each comment with a new commit on the same branch, and the PR updates itself.
5. **Merge** with **Create a merge commit** or **Rebase and merge**. Avoid squash: it folds everyone's commits into one, and grading counts each member's commits. Delete the branch after merging.

## Milestones

| Date | Milestone |
|---|---|
| 15 Dec 2026 | Proposal (not collected yet; submit when the instructor asks) |
| 22 and 29 Dec 2026 | Progress checks: a working prototype, the first baseline results and the plan for collecting comparison data |
| 5 Jan 2027 | Final code, README, data, analysis scripts and report (PDF) |
| 12, 19 or 26 Jan 2027 | Presentation |

## License

[MIT](LICENSE)
