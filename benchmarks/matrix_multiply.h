#pragma once
#include <vector>

namespace matrix_multiply {

void initMatrix(std::vector<float>& mat, size_t rows, size_t cols);
void mulCPU(const std::vector<float>& A,
            const std::vector<float>& B,
            std::vector<float>& C,
            size_t N, size_t M, size_t K);
void mulOptimizedCPU(const std::vector<float>& A,
                     const std::vector<float>& B,
                     std::vector<float>& C,
                     size_t N, size_t M, size_t K);
void mulGPU(const std::vector<float>& A,
            const std::vector<float>& B,
            std::vector<float>& C,
            size_t N, size_t M, size_t K);

} // namespace matrix_multiply
