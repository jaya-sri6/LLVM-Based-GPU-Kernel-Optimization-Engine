#include "kernel_generator.h"

namespace kernel {

__global__ void matrixMultiplyKernel(const float* A, const float* B, float* C, size_t N, size_t M, size_t K) {
    int row = blockIdx.y * blockDim.y + threadIdx.y;
    int col = blockIdx.x * blockDim.x + threadIdx.x;

    if (row >= (int)N || col >= (int)M) return;

    float value = 0.0f;
    extern __shared__ float shared[];
    size_t tileDim = blockDim.x;

    float* As = shared;
    float* Bs = shared + tileDim * tileDim;

    for (size_t t = 0; t < (K + tileDim - 1) / tileDim; ++t) {
        size_t i = row;
        size_t j = t * tileDim + threadIdx.x;

        if (i < N && j < K) {
            As[threadIdx.y * tileDim + threadIdx.x] = A[i*K + j];
        } else {
            As[threadIdx.y * tileDim + threadIdx.x] = 0.0f;
        }

        i = t * tileDim + threadIdx.y;
        j = col;
        if (i < K && j < M) {
            Bs[threadIdx.y * tileDim + threadIdx.x] = B[i*M + j];
        } else {
            Bs[threadIdx.y * tileDim + threadIdx.x] = 0.0f;
        }

        __syncthreads();

        for (size_t k = 0; k < tileDim; ++k) {
            value += As[threadIdx.y * tileDim + k] * Bs[k * tileDim + threadIdx.x];
        }

        __syncthreads();
    }

    C[row*M + col] = value;
}

} // namespace kernel
