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

## Performance Results (Actual)
Matrix Size: 1024x1024

| Method | Time (ms) | Speedup |
|--------|-----------|---------|
| Naive | 4389.06 | 1x |
| Transposed | 2049.36 | 2.14x |
| Blocked | 2360.97 | 1.86x |
| SIMD (AVX2) | 933.48 | 4.70x |
| Parallel (OpenMP) | 3022.45 | 1.45x |

*Note: Parallel performance may vary based on CPU core count and overhead. Blocked performance depends on cache size tuning.*
