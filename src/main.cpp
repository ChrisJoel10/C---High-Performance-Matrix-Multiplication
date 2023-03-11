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
    int N = 512; // Matrix size
    std::vector<std::vector<double>> A(N, std::vector<double>(N));
    std::vector<std::vector<double>> B(N, std::vector<double>(N));
    std::vector<std::vector<double>> C(N, std::vector<double>(N));

    fill_matrix(A);
    fill_matrix(B);

    std::cout << "Benchmarking Matrix Multiplication (N=" << N << ")" << std::endl;

    {
        Timer t("Naive Multiplication");
        multiply_naive(A, B, C);
    }

    {
        Timer t("Transposed Multiplication");
        multiply_transposed(A, B, C);
    }

    {
        Timer t("Blocked Multiplication");
        multiply_blocked(A, B, C);
    }

    {
        Timer t("SIMD (AVX2) Multiplication");
        multiply_simd(A, B, C);
    }

    {
        Timer t("Parallel (OpenMP) Multiplication");
        multiply_parallel(A, B, C);
    }

    return 0;
}
