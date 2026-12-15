# docs/research/

This folder holds background research: theory notes and references. They feed the introduction, theory and references sections of the [report](../report/).

Planned topics, one Markdown file each:

| File (planned) | Topic |
|---|---|
| `simd-avx2.md` | Data-level parallelism, AVX2 registers and lanes, FMA |
| `auto-vectorization.md` | When GCC vectorizes a loop, and what stops it |
| `memory-roofline.md` | Cache hierarchy, memory bandwidth and the roofline model |
| `references.md` | Every source the report cites |

- Give each claim a source: a link or citation next to the sentence it supports.
- Prefer primary sources such as the Intel Intrinsics Guide, AMD manuals, GCC documentation and papers.
- Measured numbers belong in [`results/`](../../results/), not here.
