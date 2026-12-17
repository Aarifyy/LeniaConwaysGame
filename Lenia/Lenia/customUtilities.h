#ifndef CUSTOM_UTILITIES
#define CUSTOM_UTILITIES
#include "Globals.h"

//bell shaped gaussian function
inline float bell(float x, float m, float s)
{
    return exp(-pow((x - m) / s, 2) / 2);
}

//linearly interpolate the value of the start position to the end position, step is from 0 - 1
template<typename T>
inline constexpr T lerp(T start, T end, float step)
{
    step = std::clamp(step, 0.f, 1.f);
    return start + static_cast<T>(static_cast<float>(end - start) * step);
}

//mod, only exists because cpp % doesnt wrap (b % -1 to b - 1)
constexpr int mod(int a, int b) {
    const int r{ a % b };
    return r < 0 ? r + b : r;
}

//multiply lists and the first list is edited, list should be the same size
void multiplyLists(std::vector<std::complex<float>>& in, std::span<std::complex<float>> other, std::vector<std::complex<float>>& out, int otherOffset=0)
{
    int offset{ static_cast<int>(other.size()) * otherOffset }; //offset it based on the channel (by the world size for every offset)
    for (int i{ }; i < other.size(); i++)
       out[i] = in[i + offset] * other[i];
}

constexpr void initialiseKernel(std::vector<std::complex<float>>& kernel, sf::Vector2u& size, const KernelParams& kparams)
{
    float sum{};
    std::vector<float> arr((2 * radius + 1) * (2 * radius + 1), 0);
    for (int i{}; i < arr.size(); i++)
    {
        const int x{ i % (2 * radius + 1) };
        const int y{ i / (2 * radius + 1) };
        float D{ static_cast<float>(sqrt(pow(x - radius, 2) + pow(y - radius, 2))) / radius * kparams.b.size() / kparams.r };

        const int ring{ std::min(static_cast<int>(D), static_cast<int>(kparams.b.size() - 1))}; //which ripple this cell is in
        const float posInRing{ D - static_cast<int>(D) };
        arr[i] = (D < kparams.b.size()) * kparams.b[ring] * bell(posInRing, 0.5f, 0.15f);
        sum += arr[i];
    }

    for (int i{}; i < arr.size(); i++)
        arr[i] /= sum;

    //Copy this small kernel into an extended kernel that is the same size as the worldSpace
    for (int i{}; i < arr.size(); i++) {
        const int x{ i % (2 * radius + 1) };
        const int y{ i / (2 * radius + 1) };
        const int dx{ mod((x - radius), size.x) };
        const int dy{ mod((y - radius), size.y) };
        kernel[dx + (dy * size.x)] = arr[i];
    }
}

//edit a pixel in the texture
inline void editPixel(int px, int py, std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t alpha, std::vector<std::uint8_t>& pixels, sf::Texture& texture)
{
    sf::Vector2f textureSize{ texture.getSize() };
    if (px >= 0 && px < static_cast<int>(textureSize.x) && py >= 0 && py < static_cast<int>(textureSize.y) && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
    {
        const int i = (py * textureSize.x + px) * 4;
        pixels[i] = red;
        pixels[i + 1] = green;
        pixels[i + 2] = blue;
        pixels[i + 3] = alpha;   // alpha
    }
}

//could be used to initialise the vector with dead and alive cells randomly
inline void randomisePopulation(std::vector<float>& cells)
{
    for (int i{}; i < cells.size(); i++)
    {
        cells[i] = static_cast<float>(rand()) / static_cast<float>(RAND_MAX); //random number 0 - 1
    }
}

//used to place a creature into the population at the top left corner of the grid
inline void placeCreature(std::vector<std::complex<float>>& cells, sf::Vector2u& textureSize)
{
    for (int c{}; c < creature.channels; c++)
    {
        int x{};
        int y{};
        for (int i{}; i < static_cast<int>(round(creature.height * creature.width * scale * scale)); i++)
        {
            x = i % static_cast<int>(round(creature.width * scale));
            y = i / static_cast<int>(round(creature.width * scale)); //you wanna go to the next line if the creatures, row is finished so the creature is placed correctly in the top left of the grid
            const int srcX{ static_cast<int>(x / scale) };   
            const int srcY{ static_cast<int>(y / scale) };
            cells[x + y * static_cast<int>(textureSize.x) + (c * textureSize.x * textureSize.y)] = std::complex<float>(creature.cells[srcX + srcY * creature.width + (c * creature.height * creature.width)], 0);
        }
    }
}

//paint the population onto the texture
inline void paintPopulation(std::vector<std::complex<float>>& cells, std::vector<std::uint8_t>& pixels)
{
    if (creature.channels == 1)
    {
        for (int i{}; i < cells.size(); i++)
        {
            tinycolormap::Color color{ tinycolormap::GetColor(cells[i].real(), colormapType) };
            pixels[4 * i] = static_cast<std::uint8_t>(color.r() * 255);
            pixels[4 * i + 1] = static_cast<std::uint8_t>(color.g() * 255);
            pixels[4 * i + 2] = static_cast<std::uint8_t>(color.b() * 255);
            pixels[4 * i + 3] = 255;
        }
    }
    else
    {
        int worldSize{ static_cast<int>(cells.size() / creature.channels) };
        for (int i{}; i < worldSize; i++)
        {
            pixels[4 * i] = static_cast<std::uint8_t>(cells[i].real() * 255);
            pixels[4 * i + 1] = static_cast<std::uint8_t>(cells[i + worldSize].real() * 255); //add a worldSize to get to the next channel
            pixels[4 * i + 2] = static_cast<std::uint8_t>(cells[i + 2 * worldSize].real() * 255);
            pixels[4 * i + 3] = 255;
        }
    }
}

//incremental update with growth
inline float growth(float U, float m, float s)
{
    return bell(U, m, s) * 2 - 1;
}


inline float target(float U, float m, float s, float A)
{
    return bell(U, m, s) - A;
}

inline float soft_clip(float x, float vmin, float vmax)
{
    return 1.f / (1.f + exp(-4.f * (x - 0.5f)));
}


inline void complexConvertList(std::vector<float>& in, std::vector<std::complex<float>>& out)
{
    for (int i = 0; i < in.size(); ++i)
        out[i] = std::complex<float>(in[i], 0.0f);
}

inline void nextGeneration(std::vector<std::complex<float>>& cells, std::vector<std::complex<float>>& cellsF, std::vector<std::complex<float>>*& cellsPtr, sf::Vector2u size, std::vector<std::complex<float>>& product, std::vector<float>& totalGrowth, std::vector<std::complex<float>>& kernelsF, pocketfft::shape_t& shape, pocketfft::stride_t& stride, pocketfft::shape_t& axes)
{
    if (useCuda)
        cudaNextGen(*cellsPtr, size.y, size.x, creature.channels, creature.kernels.size(), updateFrequency); //no need to swap pointers as the world is going to be copied over to gpu vram
    else
    {
        std::vector<std::complex<float>>* writePtr{ nullptr };
        if (cellsPtr == &cells)
            writePtr = &cellsF;
        else
            writePtr = &cells;

        unsigned long long worldSize{ cells.size() / creature.channels };
        int kernelCount{ static_cast<int>(kernelsF.size() / worldSize) };
        //forward transform the cells then multiply them with every kernerl then transform back
        for (int i{}; i < creature.channels; i++)
            pocketfft::c2c(shape, stride, stride, axes, pocketfft::FORWARD, (*cellsPtr).data() + (i * worldSize), (*writePtr).data() + (i * worldSize), 1.f);

        for (int i{}; i < worldSize * creature.channels; i++)
            totalGrowth[i] = 0;

        for (int k{}; k < kernelCount; k++)
        {
            multiplyLists(*writePtr, std::span(kernelsF.data() + k * worldSize, worldSize), product, creature.kernels[k].c0);
            pocketfft::c2c(shape, stride, stride, axes, pocketfft::BACKWARD, product.data(), product.data(), 1.f / static_cast<float>(size.x * size.y));

            for (int i{}; i < worldSize; i++)
            {
                if (creature.channelFuncs[creature.kernels[k].c1] == UpdateFunc::Growth)
                    totalGrowth[i + (worldSize * creature.kernels[k].c1)] += creature.kernels[k].h * growth(product[i].real(), creature.kernels[k].m, creature.kernels[k].s);
                else
                    totalGrowth[i + (worldSize * creature.kernels[k].c1)] += creature.kernels[k].h * target(product[i].real(), creature.kernels[k].m, creature.kernels[k].s, (*cellsPtr)[i + (worldSize * creature.kernels[k].c1)].real());
            }
        }

        for (int i{}; i < worldSize * creature.channels; i++)
        {
            (*writePtr)[i] = (*cellsPtr)[i] + (1.f / updateFrequency) * totalGrowth[i];
            if (creature.clip == ClipMode::Hard)
                (*writePtr)[i] = std::clamp((*writePtr)[i].real(), 0.f, 1.f);
            else
                (*writePtr)[i] = soft_clip((*writePtr)[i].real(), 0.f, 1.f);
        }

        cellsPtr = writePtr;
    }
}

#endif