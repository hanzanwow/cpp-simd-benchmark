# Auto-vectorization

Auto-vectorization is a built-in feature of a compiler that turns your ordinary loop into SIMD instructions by itself, so you don't have to write intrinsics.

## When GCC vectorizes a loop

1. **A flag turns it on.** Vectorization is enabled by `-ftree-vectorize` and is on by default at `-O3` ([GCC page](https://gcc.gnu.org/projects/tree-ssa/vectorization.html)). Newer versions of GCC (since 12.1) also do it at `-O2` ([Red Hat article](https://developers.redhat.com/index%2ephp/articles/2023/12/08/vectorization-optimization-gcc)).

2. **The CPU must support SIMD.** The compiler can only use AVX2 if you tell it the target supports it, with `-mavx2` ([GCC manual, x86 options](https://gcc.gnu.org/onlinedocs/gcc/x86-Options.html)).

3. **The loop must suit it.** It has to be safe to vectorize (see the next section).

## What stops it

You would assume the compiler does all the heavy lifting, but in reality it often can't use the hardware's SIMD ability. Why? Because it is so scared to break your code: the moment there is a little bit of overlap in memory, it may be forced to back out and run the normal scalar version.

Examples of what the compiler might be scared of:

1. **Dependence between iterations:** if one iteration uses the result of the previous one, the compiler can't merge the instructions, because it has to wait for the result before continuing the math.

```
for (i = 1; i < n; i++)
    a[i] = a[i-1] + 1;   // each step needs the previous result
```

2. **Pointer overlap (aliasing):** if two pointers might point to overlapping memory, the compiler plays it safe and runs the scalar version ([GCC page](https://gcc.gnu.org/projects/tree-ssa/vectorization.html#unvectoriz)).

So if you want to use SIMD, either restructure your code so the compiler can prove it's safe, or write the SIMD code by hand with intrinsics, as the project's AVX2 variant does.

## Sources
- GCC auto-vectorization page: https://gcc.gnu.org/projects/tree-ssa/vectorization.html
- Red Hat, "Vectorization optimization in GCC": https://developers.redhat.com/index%2ephp/articles/2023/12/08/vectorization-optimization-gcc
- GCC manual, x86 options (`-mavx2`): https://gcc.gnu.org/onlinedocs/gcc/x86-Options.html
