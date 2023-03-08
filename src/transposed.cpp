#include "matrix_mul.h"

void multiply_transposed(const std::vector<std::vector<double>>& A,
                         const std::vector<std::vector<double>>& B,
                         std::vector<std::vector<double>>& C) {
    int n = A.size();
    std::vector<std::vector<double>> B_T(n, std::vector<double>(n));

    // Transpose B
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            B_T[i][j] = B[j][i];
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            C[i][j] = 0;
            for (int k = 0; k < n; k++) {
                C[i][j] += A[i][k] * B_T[j][k]; // Access B_T row-wise
            }
        }
    }
}
