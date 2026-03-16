#include "matrix_multiply.h"
#include <algorithm>
#include <iostream>
#include <cuda_runtime.h>
#include "kernel_generator.h"

namespace matrix_multiply {

void initMatrix(std::vector<float>& mat, size_t rows, size_t cols) {
    size_t n = rows * cols;
    mat.assign(n, 0.0f);
    for (size_t i = 0; i < n; ++i) {
        mat[i] = static_cast<float>(i % 100) + 1.0f;
    }
}

void mulCPU(const std::vector<float>& A,
            const std::vector<float>& B,
            std::vector<float>& C,
            size_t N, size_t M, size_t K) {
    C.assign(N * M, 0.0f);
    for (size_t i = 0; i < N; ++i) {
        for (size_t j = 0; j < M; ++j) {
            float sum = 0.0f;
            for (size_t k = 0; k < K; ++k) {
                sum += A[i*K + k] * B[k*M + j];
            }
            C[i*M + j] = sum;
        }
    }
}

void mulOptimizedCPU(const std::vector<float>& A,
                     const std::vector<float>& B,
                     std::vector<float>& C,
                     size_t N, size_t M, size_t K) {
    C.assign(N * M, 0.0f);
    const size_t block = 8;

    for (size_t i = 0; i < N; i += block) {
        for (size_t j = 0; j < M; j += block) {
            for (size_t k = 0; k < K; k += block) {
                for (size_t ii = i; ii < std::min(i + block, N); ++ii) {
                    for (size_t kk = k; kk < std::min(k + block, K); ++kk) {
                        float a = A[ii*K + kk];
                        for (size_t jj = j; jj < std::min(j + block, M); ++jj) {
                            C[ii*M + jj] += a * B[kk*M + jj];
                        }
                    }
                }
            }
        }
    }
}

void mulGPU(const std::vector<float>& A,
            const std::vector<float>& B,
            std::vector<float>& C,
            size_t N, size_t M, size_t K) {
    const size_t sizeA = N * K;
    const size_t sizeB = K * M;
    const size_t sizeC = N * M;

    float *d_A = nullptr, *d_B = nullptr, *d_C = nullptr;
    cudaMalloc(&d_A, sizeA * sizeof(float));
    cudaMalloc(&d_B, sizeB * sizeof(float));
    cudaMalloc(&d_C, sizeC * sizeof(float));

    cudaMemcpy(d_A, A.data(), sizeA * sizeof(float), cudaMemcpyHostToDevice);
    cudaMemcpy(d_B, B.data(), sizeB * sizeof(float), cudaMemcpyHostToDevice);

    dim3 blockDim(16, 16);
    dim3 gridDim((M + blockDim.x - 1) / blockDim.x,
                 (N + blockDim.y - 1) / blockDim.y);
    size_t dynamicSharedBytes = 2 * blockDim.x * blockDim.y * sizeof(float);

    kernel::matrixMultiplyKernel<<<gridDim, blockDim, dynamicSharedBytes>>>(d_A, d_B, d_C, N, M, K);
    cudaDeviceSynchronize();

    C.assign(sizeC, 0.0f);
    cudaMemcpy(C.data(), d_C, sizeC * sizeof(float), cudaMemcpyDeviceToHost);

    cudaFree(d_A);
    cudaFree(d_B);
    cudaFree(d_C);
}

} // namespace matrix_multiply
