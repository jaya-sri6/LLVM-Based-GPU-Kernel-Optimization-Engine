#include <iostream>
#include <vector>
#include <chrono>
#include <cmath>
#include "ir_analyzer.h"
#include "optimizer.h"
#include "matrix_multiply.h"

static void generateLLVMIR(const std::string& srcFile, const std::string& llFile) {
    std::string cmd = "clang++ -O1 -S -emit-llvm " + srcFile + " -o " + llFile;
    std::cout << "[pipeline] Generating LLVM IR: " << cmd << "\n";
    int ret = std::system(cmd.c_str());
    if (ret != 0) {
        std::cerr << "[error] clang++ IR generation failed" << std::endl;
    }
}

int main() {
    std::cout << "LLVM-Based GPU Kernel Optimization Engine\n";
    const size_t N = 1024;
    const size_t M = 1024;
    const size_t K = 1024;

    // Step 1: parse and generate LLVM IR
    generateLLVMIR("benchmarks/matrix_multiply.cpp", "tmp_matrix_multiply.ll");

    // Step 2: IR analysis
    ir::LLVMIRAnalyzer analyzer("tmp_matrix_multiply.ll");
    analyzer.runAnalysis();

    // Step 3: custom optimization passes (simulation)
    opt::Optimizer optimizer;
    optimizer.runDeadCodeElimination();
    optimizer.runConstantFolding();
    optimizer.runLoopUnrolling();

    // Benchmark data
    std::vector<float> A(N*K), B(K*M), C_cpu(N*M), C_opt(N*M), C_gpu(N*M);
    matrix_multiply::initMatrix(A, N, K);
    matrix_multiply::initMatrix(B, K, M);

    // CPU baseline
    auto t0 = std::chrono::high_resolution_clock::now();
    matrix_multiply::mulCPU(A, B, C_cpu, N, M, K);
    auto t1 = std::chrono::high_resolution_clock::now();
    auto cpu_time = std::chrono::duration<double>(t1 - t0).count();

    // CPU optimized version
    t0 = std::chrono::high_resolution_clock::now();
    matrix_multiply::mulOptimizedCPU(A, B, C_opt, N, M, K);
    t1 = std::chrono::high_resolution_clock::now();
    auto cpu_opt_time = std::chrono::duration<double>(t1 - t0).count();

    // GPU version
    t0 = std::chrono::high_resolution_clock::now();
    matrix_multiply::mulGPU(A, B, C_gpu, N, M, K);
    t1 = std::chrono::high_resolution_clock::now();
    auto gpu_time = std::chrono::duration<double>(t1 - t0).count();

    // Validation
    float max_error = 0.0f;
    for (size_t i = 0; i < N*M; ++i) {
        max_error = std::max(max_error, std::fabs(C_cpu[i] - C_gpu[i]));
        max_error = std::max(max_error, std::fabs(C_cpu[i] - C_opt[i]));
    }

    std::cout << "\nDataset Size: " << N*K << " (N*K)\n";
    std::cout << "CPU (Original): " << cpu_time << " seconds\n";
    std::cout << "CPU (Optimized): " << cpu_opt_time << " seconds\n";
    std::cout << "GPU (CUDA): " << gpu_time << " seconds\n";
    std::cout << "Speedup CPU Optimized: " << cpu_time / cpu_opt_time << "x\n";
    std::cout << "Speedup GPU: " << cpu_time / gpu_time << "x\n";
    std::cout << "Max error: " << max_error << "\n";

    return 0;
}
