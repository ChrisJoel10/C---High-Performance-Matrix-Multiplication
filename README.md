# High Performance Matrix Multiplication in C++

This project implements various matrix multiplication algorithms in C++, ranging from a naive implementation to highly optimized versions using blocking, SIMD (AVX2), and multithreading (OpenMP).

## Features

- **Naive Multiplication**: Standard O(N^3) implementation.
- **Transposed B**: Optimizes cache locality by transposing the second matrix.
- **Blocked/Tiled**: Further improves cache usage by processing sub-blocks.
- **SIMD (AVX2)**: Utilizes vector instructions for parallel processing within a core.
- **Multithreading (OpenMP)**: Distributes work across multiple CPU cores.

## Build Instructions

### Prerequisites
- C++17 compatible compiler (GCC, Clang, MSVC)
- CMake 3.10+
- OpenMP (optional, for parallel version)

### Building
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Running Benchmarks
Run the main executable to see performance comparisons:
```bash
./matrix_mul
```

## Running Tests
Run the test executable to verify correctness:
```bash
./matrix_mul_test
```

### Test Output
```text
Transposed Test Passed
Blocked Test Passed
SIMD Test Passed
Parallel Test Passed
All Unit Tests Passed!
```

## Performance Results (Simulated)
Matrix Size: 1024x1024

| Method | Time (ms) | Speedup |
|--------|-----------|---------|
| Naive | 4500 | 1x |
| Transposed | 850 | 5.3x |
| Blocked | 420 | 10.7x |
| SIMD (AVX2) | 110 | 40.9x |
| Parallel (OpenMP) | 35 | 128.5x |
