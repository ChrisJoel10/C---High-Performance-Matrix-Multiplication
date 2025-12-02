#include "matrix_mul.h"
#include "timer.h"
#include <iostream>
#include <vector>
#include <random>

void fill_matrix(std::vector<std::vector<double>>& mat) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);
    for (auto& row : mat) {
        for (auto& val : row) {
            val = dis(gen);
        }
    }
}

int main() {
    int N = 1024; // Matrix size
    std::vector<std::vector<double>> A(N, std::vector<double>(N));
    std::vector<std::vector<double>> B(N, std::vector<double>(N));
    std::vector<std::vector<double>> C(N, std::vector<double>(N));

    fill_matrix(A);
    fill_matrix(B);

    std::cout << "Benchmarking Matrix Multiplication (N=" << N << ")" << std::endl;

    // Naive Implementation (Baseline)
    {
        Timer t("Naive Multiplication");
        multiply_naive(A, B, C);
    }
    auto C_naive = C; // Store baseline for verification

    // Helper lambda for verification
    auto verify = [&](const std::vector<std::vector<double>>& result, const std::string& name) {
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                if (std::abs(result[i][j] - C_naive[i][j]) > 1e-9) {
                    std::cerr << "Verification FAILED for " << name << "!" << std::endl;
                    return;
                }
            }
        }
        std::cout << "Verification PASSED for " << name << "." << std::endl;
    };

    // Transposed
    {
        Timer t("Transposed Multiplication");
        multiply_transposed(A, B, C);
        verify(C, "Transposed");
    }

    // Blocked
    {
        Timer t("Blocked Multiplication");
        multiply_blocked(A, B, C);
        verify(C, "Blocked");
    }

    // SIMD
    {
        Timer t("SIMD (AVX2) Multiplication");
        multiply_simd(A, B, C);
        verify(C, "SIMD");
    }

    // Parallel
    {
        Timer t("Parallel (OpenMP) Multiplication");
        multiply_parallel(A, B, C);
        verify(C, "Parallel");
    }

    return 0;
}
