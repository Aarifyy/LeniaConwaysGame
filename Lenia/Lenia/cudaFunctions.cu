#include "CudaFunctions.h"

struct kernelParamsGpu {
	int c0{};
	int c1{};
	float h{};
	float m{};
	float s{};
	kernelParamsGpu(int _c0, int _c1, float _h, float _m, float _s)
		: c0(_c0), c1(_c1), h(_h), m(_m), s(_s) {}
};

cufftComplex* d_world{};
cufftComplex* d_tempWorld{};
cufftComplex* d_otherWorld{};
float* d_totalGrowth{};
cufftComplex* d_data{};
cufftComplex* d_kernelsF{};
kernelParamsGpu* d_kernelParams{};
cufftHandle worldCufftPlan{}; //plan to carry out ffts for as many channels there are
cufftHandle dataCufftPlan{}; //need a seperate plan so it can carry out as many ffts as there are kernels


__global__ void cudaConvolve(cufftComplex* world, cufftComplex* data, cufftComplex* kernels, kernelParamsGpu* kernelParams, int worldSize, int kernelCount)
{
	unsigned int i{ blockIdx.x * blockDim.x + threadIdx.x }; //think of this as an iterator for kernels, where each kernel is contiguously orded in worldSize amount of elements
	if (i >= worldSize * kernelCount) return; //out of range
	unsigned int channelIndex{ i % worldSize }; //denotes the index of the current kernel/channel
	unsigned int k{ i / worldSize }; //denotes which kernel were in

	cufftComplex a{ world[kernelParams[k].c0 * worldSize + channelIndex] }; //gets the cell data in the correct channel
	cufftComplex b{ kernels[i] };
	data[i] = cufftComplex{ a.x * b.x - a.y * b.y, a.x * b.y + a.y * b.x }; //complex multiplication
}

__global__ void cudaGrowth(float* totalGrowth, cufftComplex* data, kernelParamsGpu* kernelParams, int worldSize, int kernelCount)
{
	unsigned int i{ blockIdx.x * blockDim.x + threadIdx.x }; //iterator for data
	if (i >= worldSize * kernelCount) return; //out of range

	unsigned int channelIndex{ i % worldSize }; //denotes the index of the current kernel/channel
	unsigned int k{ i / worldSize }; //denotes which kernel were in
	data[i].x /= worldSize; data[i].y /= worldSize; //normalise data before its used as the ifft doesnt do this
	float growth{ (expf(-(((data[i].x - kernelParams[k].m) / kernelParams[k].s) * ((data[i].x - kernelParams[k].m) / kernelParams[k].s)) / 2) * 2.f - 1.f) };
	atomicAdd(&totalGrowth[kernelParams[k].c1 * worldSize + channelIndex], kernelParams[k].h * growth);
}

__global__ void cudaAddGrowth(cufftComplex* world, cufftComplex* otherWorld, float* totalGrowth, int worldSize, int channels, float updateFrequency)
{
	unsigned int i{ blockIdx.x * blockDim.x + threadIdx.x };
	if (i >= worldSize * channels) return; //get rid of all of the threads that have calculated total growth but will go out of range for the next part
	otherWorld[i] = cufftComplex{ __saturatef(world[i].x + (1.f / updateFrequency) * totalGrowth[i]), 0.f };
}

bool InitCuda(int H, int W, int channels, int kernels, std::vector<std::complex<float>>& kernelsF, const Creature& creature)
{
	int worldSize{ H * W };
	checkError(cudaMalloc(&d_world, static_cast<size_t>(worldSize * channels * sizeof(cufftComplex))), "1");
	checkError(cudaMalloc(&d_data, static_cast<size_t>(worldSize * kernels * sizeof(cufftComplex))), "2");
	checkError(cudaMalloc(&d_kernelsF, static_cast<size_t>(worldSize * kernels * sizeof(cufftComplex))), "3");
	checkError(cudaMalloc(&d_totalGrowth, static_cast<size_t>(worldSize * channels * sizeof(float))), "4");
	checkError(cudaMalloc(&d_kernelParams, static_cast<size_t>(creature.kernels.size() * sizeof(kernelParamsGpu))), "5");
	checkError(cudaMalloc(&d_otherWorld, static_cast<size_t>(worldSize * channels * sizeof(cufftComplex))), "6");
	checkError(cudaMalloc(&d_tempWorld, static_cast<size_t>(worldSize * channels * sizeof(cufftComplex))), "7");

	checkError(cudaMemcpy(d_kernelsF, kernelsF.data(), static_cast<size_t>(kernelsF.size() * sizeof(cufftComplex)), cudaMemcpyHostToDevice), "8");

	int worldDim[2] = { H, W };
	checkFFT(cufftPlanMany(&worldCufftPlan, 2, worldDim, nullptr, 1, worldSize, nullptr, 1, worldSize, CUFFT_C2C, channels), "9");
	checkFFT(cufftPlanMany(&dataCufftPlan, 2, worldDim, nullptr, 1, worldSize, nullptr, 1, worldSize, CUFFT_C2C, kernels), "10");


	std::vector<kernelParamsGpu> h_kernelParamsGpu{};
	for (KernelParams kernel : creature.kernels)
		h_kernelParamsGpu.push_back(kernelParamsGpu(kernel.c0, kernel.c1, kernel.h, kernel.m, kernel.s));

	checkError(cudaMemcpy(d_kernelParams, h_kernelParamsGpu.data(), static_cast<size_t>(creature.kernels.size() * sizeof(kernelParamsGpu)), cudaMemcpyHostToDevice), "11");

	return true;
}

void cudaDestroy()
{
	cudaFree(d_world);
	cudaFree(d_data);
	cudaFree(d_kernelsF);
	cudaFree(d_kernelParams);
	cudaFree(d_otherWorld);
	cudaFree(d_totalGrowth);
	cudaFree(d_tempWorld);
	cufftDestroy(worldCufftPlan); 
	cufftDestroy(dataCufftPlan);
}

void cudaNextGen(std::vector<std::complex<float>>& world, int H, int W, int channels, int kernels, float updateFrequency)
{
	int worldSize{ H * W };
	checkError(cudaMemcpy(d_world, world.data(), static_cast<size_t>(sizeof(cufftComplex) * channels * worldSize), cudaMemcpyHostToDevice), "12");
	checkFFT(cufftExecC2C(worldCufftPlan, d_world, d_tempWorld, CUFFT_FORWARD), "13");

	cudaConvolve << <(worldSize * kernels + 255) / 256, 256 >> > (d_tempWorld, d_data, d_kernelsF, d_kernelParams, worldSize, kernels);
	checkError(cudaGetLastError(), "cudaConvolve");
	checkFFT(cufftExecC2C(dataCufftPlan, d_data, d_data, CUFFT_INVERSE), "14");

	checkError(cudaMemset(d_totalGrowth, 0, static_cast<size_t>(sizeof(float) * worldSize * channels)), "15");
	cudaGrowth << <(worldSize * kernels + 255) / 256, 256 >> > (d_totalGrowth, d_data, d_kernelParams, worldSize, kernels);
	checkError(cudaGetLastError(), "cudaGrowth");
	cudaAddGrowth << <(worldSize * channels + 255) / 256, 256 >> > (d_world, d_otherWorld, d_totalGrowth, worldSize, channels, updateFrequency);
	checkError(cudaGetLastError(), "cudaAddGrowth");

	checkError(cudaMemcpy(world.data(), d_otherWorld, static_cast<size_t>(sizeof(std::complex<float>) * channels * worldSize), cudaMemcpyDeviceToHost), "16");
}

void checkFFT(cufftResult r, const char* what) 
{
	if (r != CUFFT_SUCCESS)
		printf("%s failed with cuFFT code %d\n", what, (int)r);
}

void checkError(cudaError_t err, const char* what) {
	if (err != cudaSuccess)
		printf("%s failed: %s\n", what, cudaGetErrorString(err));
}

