# data/

This folder holds notes on the input data, and small sample images for the demo.

- **Benchmark inputs are generated in code** by `src/common/data_gen` with a fixed seed, so every run sees the same data and no large files are committed.
- `sample/` (planned) will hold a few small images for the live demo and for checking blur and grayscale output by eye.
- `generated/` is for local large files and is ignored by git.

The assignment asks for a sample dataset. The generator and `sample/` together cover it.
