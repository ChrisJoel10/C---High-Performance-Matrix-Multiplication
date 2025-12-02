#include "matrix_mul.h"
#include <algorithm>

void multiply_blocked(const std::vector<std::vector<double>>& A,
                      const std::vector<std::vector<double>>& B,
                      std::vector<std::vector<double>>& C) {
    int n = A.size();
    int block_size = 64; // Block size can be tuned

    // Clear C
    for (auto& row : C) {
        std::fill(row.begin(), row.end(), 0.0);
    }

    for (int i = 0; i < n; i += block_size) {
        for (int j = 0; j < n; j += block_size) {
            for (int k = 0; k < n; k += block_size) {
                // Multiply blocks
                for (int ii = i; ii < std::min(i + block_size, n); ii++) {
                    for (int jj = j; jj < std::min(j + block_size, n); jj++) {
                        double sum = 0;
                        for (int kk = k; kk < std::min(k + block_size, n); kk++) {
                            sum += A[ii][kk] * B[kk][jj];
                        }
                        C[ii][jj] += sum;
                    }
                }
            }
        }
    }
}
