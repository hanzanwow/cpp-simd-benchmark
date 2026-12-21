# Memory, bandwidth and the roofline model

This file explains why code is sometimes limited by memory and not by the CPU, ending with the roofline model.

## Cache hierarchy

When the CPU computes, it needs data, so it fetches it from main memory, but that is expensive and wastes time. Think of a chef and their ingredients: it is better to keep the ingredients you use often near you instead of going to the pantry every time. So the CPU keeps frequently used data close by, in a cache, and decides which data deserves priority.

Closer to the CPU means smaller and faster, and each extra level is bigger and slower than the one before ([Drepper, LWN](https://lwn.net/Articles/252125/)):

- **L1:** smallest and fastest, closest to the core, stores the data used most.
- **L2:** bigger and a bit slower.
- **L3:** bigger again, usually shared between cores ([Drepper, LWN](https://lwn.net/Articles/252125/)).
- **DRAM (main memory):** huge but far slower.

Many CPUs have three cache levels ([Drepper, LWN](https://lwn.net/Articles/252125/)), and a few add a fourth: for example, the IBM Power8 has an L4 cache ([OpenPOWER@UNICAMP blog](https://openpower.ic.unicamp.br/post/series-ibm-power/)). When the CPU needs data, it looks through the levels in order. For example: not found in L1 -> found in L2 -> copied back to L1 -> sent to the CPU ([Barry and Crowley, 2012](https://www.sciencedirect.com/science/article/pii/B9780123914903000059)).

## Memory bandwidth

Memory bandwidth is how many bytes per second can move between the CPU and the DRAM, measured in GB/s. The benchmark results record it as `gb_per_s`. The figure that matters is the bandwidth measured by a benchmark, not the number printed on the DRAM chips ([Roofline paper](https://escholarship.org/uc/item/78h8v7mr)).

## Arithmetic intensity

Arithmetic intensity is how many calculations you do for each byte you move from memory, in FLOPs per byte ([LBL](https://crd.lbl.gov/divisions/amcr/computer-science-amcr/par/research/roofline/introduction)). For example, in a dot product each step loads 8 bytes and does 2 operations, so about 0.25 FLOP per byte.

## The roofline model

The roofline model shows the best performance a kernel can reach. The limit is whichever is smaller: the CPU's peak compute speed, or bandwidth × arithmetic intensity ([Roofline paper](https://escholarship.org/uc/item/78h8v7mr)).

```
performance
   |           ____________  compute peak (flat "roof")
   |         /
   |       /    slope = memory bandwidth
   |     /
   |   /
   |_/______________________  arithmetic intensity (FLOPs per byte)
    memory-bound | compute-bound
```

- On the left (low intensity), the kernel is **memory-bound**: it waits for data, and a faster CPU would not help.
- On the right (high intensity), it is **compute-bound**: memory keeps up, and the CPU's calculating speed is the limit.

The point where the slope meets the flat roof is the ridge point ([Roofline paper](https://escholarship.org/uc/item/78h8v7mr)). A kernel needs an arithmetic intensity above it to reach the compute peak. The project's data size sweep (from L1 cache out to DRAM) lets us see how performance changes as the data moves further from the CPU.

## Sources
- Williams, Waterman and Patterson, "Roofline: An Insightful Visual Performance Model" (CACM, 2009): https://escholarship.org/uc/item/78h8v7mr
- LBL, Introduction to the Roofline model: https://crd.lbl.gov/divisions/amcr/computer-science-amcr/par/research/roofline/introduction
- Drepper, "What Every Programmer Should Know About Memory, Part 2: CPU Caches" (LWN, 2007): https://lwn.net/Articles/252125/
- Barry and Crowley, *Modern Embedded Computing* (2012), "Cache Hierarchy": https://www.sciencedirect.com/science/article/pii/B9780123914903000059
- OpenPOWER@UNICAMP, "IBM Power Systems - Power8, Power9 and Power10": https://openpower.ic.unicamp.br/post/series-ibm-power/
