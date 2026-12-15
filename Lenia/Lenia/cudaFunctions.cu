#include "CudaFunctions.h"
#include <cufft.h>
#include <cstdio>
#include <cuda_runtime.h>   // cudaMalloc, cudaMemcpy, kernel launches
#include <device_launch_parameters.h>

__global__ void VectorAdd(int* a, int* b, int* c)
{
	int i = threadIdx.x;
	c[i] = a[i] + b[i];

	return;
}

void check(cudaError_t err, const char* what) {
	if (err != cudaSuccess)
		printf("%s failed: %s\n", what, cudaGetErrorString(err));
}

int gpuCheck() {
	int a[] = { 1, 2, 3 };
	int b[] = { 4, 5 ,6 };
	int c[3] = { 0 };

	int* cudaA = 0;
	int* cudaB = 0;
	int* cudaC = 0;

	cudaMalloc(&cudaA, sizeof(a));
	cudaMalloc(&cudaB, sizeof(b));
	cudaMalloc(&cudaC, sizeof(c));

	cudaMemcpy(cudaA, a, sizeof(a), cudaMemcpyHostToDevice);
	cudaMemcpy(cudaB, b, sizeof(b), cudaMemcpyHostToDevice);
	 

	VectorAdd <<<1, sizeof(a) / sizeof(int) >>> (cudaA, cudaB, cudaC);
	check(cudaGetLastError(), "kernel launch");        // did it start?
	check(cudaDeviceSynchronize(), "kernel run");

	cudaMemcpy(c, cudaC, sizeof(c), cudaMemcpyDeviceToHost);

	return c[0] + c[1] + c[2];
}

