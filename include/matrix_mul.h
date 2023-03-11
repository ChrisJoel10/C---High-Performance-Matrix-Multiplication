#ifndef MATRIX_MUL_H
#define MATRIX_MUL_H

#include <vector>
#include <iostream>

// Naive matrix multiplication
void multiply_naive(const std::vector<std::vector<double>>& A,
                    const std::vector<std::vector<double>>& B,
                    std::vector<std::vector<double>>& C);

// Transposed matrix multiplication
void multiply_transposed(const std::vector<std::vector<double>>& A,
                         const std::vector<std::vector<double>>& B,
                         std::vector<std::vector<double>>& C);

// Blocked matrix multiplication
void multiply_blocked(const std::vector<std::vector<double>>& A,
                      const std::vector<std::vector<double>>& B,
                      std::vector<std::vector<double>>& C);

// SIMD (AVX2) matrix multiplication
void multiply_simd(const std::vector<std::vector<double>>& A,
                   const std::vector<std::vector<double>>& B,
                   std::vector<std::vector<double>>& C);

// Parallel (OpenMP) matrix multiplication
void multiply_parallel(const std::vector<std::vector<double>>& A,
                       const std::vector<std::vector<double>>& B,
                       std::vector<std::vector<double>>& C);

#endif // MATRIX_MUL_H
