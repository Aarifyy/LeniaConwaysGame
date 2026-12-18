#ifndef CUDA_FUNCTIONS
#define CUDA_FUNCTIONS
#include <cufft.h>
#include <cstdio>
#include <cuda_runtime.h>   // cudaMalloc, cudaMemcpy, kernel launches
#include <device_launch_parameters.h>
#include <vector>
#include <complex>
#include "Creatures.h"


void InitCuda(int H, int W, std::uint8_t channels, std::uint8_t kernels, std::vector<std::complex<float>>& kernelsF, const Creature& creature);

void cudaNextGen(std::vector<std::complex<float>>& world, int H, int W, std::uint8_t channels, std::uint8_t kernels, float updateFrequency);

void cudaDestroy();

void checkFFT(cufftResult r, const char* what);

void checkError(cudaError_t err, const char* what);

#endif