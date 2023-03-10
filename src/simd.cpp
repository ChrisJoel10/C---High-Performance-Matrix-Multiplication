#include "matrix_mul.h"
#include <immintrin.h>

void multiply_simd(const std::vector<std::vector<double>>& A,
                   const std::vector<std::vector<double>>& B,
                   std::vector<std::vector<double>>& C) {
    int n = A.size();
    
    // Transpose B for better SIMD access
    std::vector<std::vector<double>> B_T(n, std::vector<double>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            B_T[i][j] = B[j][i];
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            __m256d sum_vec = _mm256_setzero_pd();
            for (int k = 0; k < n; k += 4) {
                __m256d a_vec = _mm256_loadu_pd(&A[i][k]);
                __m256d b_vec = _mm256_loadu_pd(&B_T[j][k]);
                sum_vec = _mm256_fmadd_pd(a_vec, b_vec, sum_vec);
            }
            double sum_arr[4];
            _mm256_storeu_pd(sum_arr, sum_vec);
            C[i][j] = sum_arr[0] + sum_arr[1] + sum_arr[2] + sum_arr[3];
        }
    }
}
