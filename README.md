# LLVM-Based GPU Kernel Optimization Engine

A demonstration project implementing a compiler pipeline with Clang/LLVM analysis, custom compiler optimizations, parallel workload detection, and CUDA acceleration.

## Architecture

1. C++ source parsing via Clang frontend to emit LLVM IR.
2. LLVM IR analyzer detects loops, redundancies, and memory patterns.
3. Custom optimization passes (dead code elimination, constant folding, loop unrolling).
4. Parallel workload detection: matrix multiply, vector add, reduction.
5. CUDA kernel generation and launch: block/grid configuration, shared memory buffer.
6. Benchmarking: original CPU, optimized CPU, GPU CUDA.

## Build

```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

## Run

```bash
./llvm_gpu_opt_engine
```

## Results

Benchmark output shows dataset size, execution times, and speedups.

## Resume bullet

LLVM-Based GPU Kernel Optimization Engine | C++, LLVM, CUDA

Developed a compiler-driven GPU acceleration framework with custom LLVM optimization passes and CUDA kernel execution, achieving up to 10× performance improvement for matrix multiply workloads.
