#pragma once

namespace kernel {

__global__ void matrixMultiplyKernel(const float* A, const float* B, float* C, size_t N, size_t M, size_t K);

} // namespace kernel
