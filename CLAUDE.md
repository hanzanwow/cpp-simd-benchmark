# CLAUDE.md

CPE-202 student project, topic #13. Three kernels (dot product, grayscale, 3×3 box blur), each built as Scalar, Auto-vectorized and AVX2 intrinsics, compared on speedup, instruction count and memory-bandwidth limits. A team of three, split by role (code, research and data collection, tests and analysis); the Team table in `README.md` maps members to folders. Every folder's `README.md` states its purpose and planned files: read it before adding files there.

## Learning project

The team writes the kernel bodies in `src/kernels/`. For kernel work, act as a tutor: explain the concept, name the intrinsic or compiler behaviour to look up, review the member's code, and leave the implementation to them. Infrastructure (CMake, runner, tests, scripts, plots) may be written on request.

## Build contract

Variant flags come from file names: the table in `src/kernels/README.md` is the single source of truth. Read it before editing CMake or adding a kernel source. Scalar and Auto are one source (`<k>_plain.cpp`) compiled twice, so an edit there changes both variants.

## Target

x86-64 with AVX2 + FMA, GCC 15, C++23, single thread. NEON, AVX-512 and runtime dispatch are out of scope.

## Measuring

- On the shared bench host, measurements run as `scripts/with-bench-lock.sh scripts/run_bench.sh`. Builds and tests run outside the lock; GitHub Actions has no lock file.
- `perf` counts user-space events only: `instructions:u`, `cycles:u`.
- The runner measures one configuration per process; loops over sizes and variants live in `scripts/`.

## Workflow

`main` changes only through pull requests; the team's steps are in `README.md` under "Workflow".

- Commit on a branch named `<area>/<short-name>` (for example `kernel/dot-avx2`, `build/cmake`). If the current branch is `main`, create one first.
- Push the branch and open a PR into `main`. Leave approval and merging to the team.
- Grading rewards small, regular commits from every member, starting in week 1, so keep commits small and keep each member's commits in their own name.
