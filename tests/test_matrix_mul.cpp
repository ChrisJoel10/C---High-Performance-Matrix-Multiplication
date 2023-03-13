#include "matrix_mul.h"
#include <cassert>
#include <iostream>
#include <vector>
#include <cmath>

bool are_matrices_equal(const std::vector<std::vector<double>>& A,
                        const std::vector<std::vector<double>>& B) {
    if (A.size() != B.size() || A[0].size() != B[0].size()) return false;
    for (size_t i = 0; i < A.size(); ++i) {
        for (size_t j = 0; j < A[0].size(); ++j) {
            if (std::abs(A[i][j] - B[i][j]) > 1e-9) return false;
        }
    }
    return true;
}

int main() {
    int N = 64;
    std::vector<std::vector<double>> A(N, std::vector<double>(N, 1.0));
    std::vector<std::vector<double>> B(N, std::vector<double>(N, 2.0));
    std::vector<std::vector<double>> C_naive(N, std::vector<double>(N));
    std::vector<std::vector<double>> C_test(N, std::vector<double>(N));

    // Baseline
    multiply_naive(A, B, C_naive);

    // Test Transposed
    multiply_transposed(A, B, C_test);
    assert(are_matrices_equal(C_naive, C_test));
    std::cout << "Transposed Test Passed" << std::endl;

    // Test Blocked
    std::fill(C_test.begin(), C_test.end(), std::vector<double>(N, 0.0)); // Reset
    multiply_blocked(A, B, C_test);
    assert(are_matrices_equal(C_naive, C_test));
    std::cout << "Blocked Test Passed" << std::endl;

    // Test SIMD
    std::fill(C_test.begin(), C_test.end(), std::vector<double>(N, 0.0));
    multiply_simd(A, B, C_test);
    assert(are_matrices_equal(C_naive, C_test));
    std::cout << "SIMD Test Passed" << std::endl;

    // Test Parallel
    std::fill(C_test.begin(), C_test.end(), std::vector<double>(N, 0.0));
    multiply_parallel(A, B, C_test);
    assert(are_matrices_equal(C_naive, C_test));
    std::cout << "Parallel Test Passed" << std::endl;

    std::cout << "All Unit Tests Passed!" << std::endl;
    return 0;
}
