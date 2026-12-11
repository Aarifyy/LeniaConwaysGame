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
void multiplyLists(std::vector<std::complex<float>>& out, std::vector<std::complex<float>>& other)
{
    for (int i{}; i < out.size(); i++)
    {
        out[i] *= other[i];
    }
}

constexpr void initialiseKernel(std::vector<float>& kernel, sf::Vector2u& size)
{
    float sum{};
    std::vector<float> arr((2 * radius + 1) * (2 * radius + 1), 0);
    for (int i{}; i < arr.size(); i++)
    {
        const int x{ i % (2 * radius + 1) };
        const int y{ i / (2 * radius + 1) };
        float D{ static_cast<float>(sqrt(pow(x - radius, 2) + pow(y - radius, 2))) / radius * rings };

        const int ring{ std::min(static_cast<int>(D), rings - 1) }; //which ripple this cell is in
        const float posInRing{ D - static_cast<int>(D) };
        arr[i] = (D < rings) * creature.b[ring] * bell(posInRing, 0.5f, 0.15f);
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
    if (px >= 0 && px < (int)textureSize.x && py >= 0 && py < (int)textureSize.y
        && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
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
inline void placeCreature(std::vector<std::complex<float>>& cells, sf::Texture& texture)
{
    sf::Vector2f textureSize{ texture.getSize() };
    int x{};
    int y{};
    for (int i{}; i < creature.cells.size(); i++)
    {
        x = i % creature.width;
        y = i / creature.width; //you wanna go to the next line if the creatures, row is finished so the creature is placed correctly in the top left of the grid
        cells[x + y * static_cast<int>(textureSize.x)] = std::complex<float>(creature.cells[i], 0);
    }
}

//paint the population onto the texture
inline void paintPopulation(std::vector<std::complex<float>>& cells, std::vector<std::uint8_t>& pixels)
{
    for (int i{}; i < cells.size(); i++)
    {
        tinycolormap::Color color{ tinycolormap::GetColor(cells[i].real(), colormapType)};


        pixels[4 * i] = static_cast<std::uint8_t>(color.r() * 256);
        pixels[4 * i + 1] = static_cast<std::uint8_t>(color.g() * 256);
        pixels[4 * i + 2] = static_cast<std::uint8_t>(color.b() * 256);
        pixels[4 * i + 3] = 255;
    }
}

//incremental update with growth
inline float growth(float neighbours)
{
    return bell(neighbours, creature.m, creature.s) * 2 - 1;
}

inline void complexConvertList(std::vector<float>& in, std::vector<std::complex<float>>& out)
{
    for (int i = 0; i < in.size(); ++i)
        out[i] = std::complex<float>(in[i], 0.0f);
}

inline void nextGeneration(std::vector<std::complex<float>>& cells, std::vector<std::complex<float>>& cellsF, std::vector<std::complex<float>>*& cellsPtr, sf::Vector2u size, std::vector<std::complex<float>>& kernelF, pocketfft::shape_t& shape, pocketfft::stride_t& stride, pocketfft::shape_t& axes)
{
    std::vector<std::complex<float>>* writePtr{ nullptr }; 
    if (cellsPtr == &cells)
        writePtr = &cellsF;
    else
        writePtr = &cells;

    pocketfft::c2c(shape, stride, stride, axes, pocketfft::FORWARD, (*cellsPtr).data(), (*writePtr).data(), 1.f);
    multiplyLists(*writePtr, kernelF);
    pocketfft::c2c(shape, stride, stride, axes, pocketfft::BACKWARD, (*writePtr).data(), (*writePtr).data(), 1.f / static_cast<float>(size.x * size.y));

    for (int i{}; i < kernelF.size(); i++)
    {
        (*writePtr)[i] = (*cellsPtr)[i] + (1.f / updateFrequency) * growth((*writePtr)[i].real());
        (*writePtr)[i] = std::clamp((*writePtr)[i].real(), 0.f, 1.f);
    }

    cellsPtr = writePtr;
}

#endif