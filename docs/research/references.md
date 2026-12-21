# References

Every source cited in the research notes, grouped by the file that uses it.

## simd-avx2.md

- Intel, *Intel Intrinsics Guide* (AVX2 and FMA instructions): https://www.intel.com/content/www/us/en/docs/intrinsics-guide/index.html#avxnewtechs=AVX2
- Wikipedia, "Advanced Vector Extensions" (AVX2 year, YMM registers, FMA): https://en.wikipedia.org/wiki/Advanced_Vector_Extensions
- Wikipedia, "Haswell (microarchitecture)": https://en.wikipedia.org/wiki/Haswell_(microarchitecture)

## auto-vectorization.md

- GCC, "Auto-vectorization in GCC": https://gcc.gnu.org/projects/tree-ssa/vectorization.html
- Jelínek, J., "Vectorization optimization in GCC" (Red Hat Developer, 8 December 2023): https://developers.redhat.com/index%2ephp/articles/2023/12/08/vectorization-optimization-gcc
- GCC manual, "x86 Options" (`-mavx2`): https://gcc.gnu.org/onlinedocs/gcc/x86-Options.html

## memory-roofline.md

- Williams, S., Waterman, A. and Patterson, D., "Roofline: An Insightful Visual Performance Model for Multicore Architectures", *Communications of the ACM*, 2009: https://escholarship.org/uc/item/78h8v7mr
- Lawrence Berkeley National Laboratory, "Introduction to the Roofline Model": https://crd.lbl.gov/divisions/amcr/computer-science-amcr/par/research/roofline/introduction
- Drepper, U., "What Every Programmer Should Know About Memory, Part 2: CPU Caches", LWN.net, 2007: https://lwn.net/Articles/252125/
- Barry, P. and Crowley, P., *Modern Embedded Computing*, 2012, "Cache Hierarchy": https://www.sciencedirect.com/science/article/pii/B9780123914903000059
- OpenPOWER@UNICAMP, "IBM Power Systems - Power8, Power9 and Power10": https://openpower.ic.unicamp.br/post/series-ibm-power/
