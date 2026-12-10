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
        float D{ static_cast<float>(sqrt(pow(x - radius, 2) + pow(y - radius, 2))) / radius };

        arr[i] = (D < 1) * bell(D, 0.5f, 0.15f);
        sum += arr[i];
    }

    for (int i{}; i < arr.size(); i++)
    {
        arr[i] /= sum;
    }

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
inline void placeCreature(std::vector<float>& cells, sf::Texture& texture)
{
    sf::Vector2f textureSize{ texture.getSize() };
    int x{};
    int y{};
    for (int i{}; i < creature.cells.size(); i++)
    {
        x = i % creature.width;
        y = i / creature.width; //you wanna go to the next line if the creatures, row is finished so the creature is placed correctly in the top left of the grid
        cells[x + y * static_cast<int>(textureSize.x)] = creature.cells[i];
    }
}

//paint the population onto the texture
inline void paintPopulation(std::vector<float>& cells, std::vector<std::uint8_t>& pixels)
{
    for (int i{}; i < cells.size(); i++)
    {
        tinycolormap::Color color{ tinycolormap::GetColor(cells[i], colormapType) };


        pixels[4 * i] = static_cast<std::uint8_t>(color.r() * 256);
        pixels[4 * i + 1] = static_cast<std::uint8_t>(color.g() * 256);
        pixels[4 * i + 2] = static_cast<std::uint8_t>(color.b() * 256);
        pixels[4 * i + 3] = 255;
    }
}


inline float getNeighbours(int index, std::vector<float>* cellsPtr, sf::Texture& texture, std::vector<float>& kernel)
{
    sf::Vector2f size{ texture.getSize() };
    const int length{ static_cast<int>(size.x) };
    const int height{ static_cast<int>(size.y) };
    //convert to 2D rather than 1D to allow wrapping of cells so its practically in an "infinite" space
    const int x{ index % length };
    const int y{ index / length };

    float neighbours{};
    const int kernalDim{ 2 * radius + 1 };
    for (int i{}; i < kernel.size(); i++)
    {
        const int xoffset{ (i % kernalDim) - radius }; //find offset for current value
        const int yoffset{ (i / kernalDim) - radius };
        neighbours += kernel[i] * (*cellsPtr)[mod(y + yoffset, height) * length + mod(x + xoffset, length)];
    }

    return neighbours;
}

//incremental update with growth
inline float growth(float neighbours)
{
    //return 0 + (neighbours == 3.f) - ((neighbours < 2.f) || (neighbours > 3.f));
    return bell(neighbours, creature.m, creature.s) * 2 - 1;
}

inline void complexConvertList(std::vector<float>& in, std::vector<std::complex<float>>& out)
{
    for (int i = 0; i < in.size(); ++i)
        out[i] = std::complex<float>(in[i], 0.0f);
}

inline void nextGeneration(std::vector<float>& cells1, std::vector<float>& cells2, std::vector<float>*& cellsPtr, sf::Texture& texture, std::vector<std::complex<float>>& kernelF, pocketfft::shape_t& shape, pocketfft::stride_t& stride, pocketfft::shape_t& axes)
{
    //whatever vector is being pointed at in cellsPtr is the one we want to read from so write to the other
    std::vector<float>* writePtr{ nullptr };
    if (&cells1 == cellsPtr)
        writePtr = &cells2;
    else
        writePtr = &cells1;

    sf::Vector2u size{ texture.getSize() };
    std::vector<std::complex<float>> cellsF(kernelF.size(), 0);
    complexConvertList(*cellsPtr, cellsF);

    pocketfft::c2c(shape, stride, stride, axes, pocketfft::FORWARD, cellsF.data(), cellsF.data(), 1.f);
    multiplyLists(cellsF, kernelF);
    pocketfft::c2c(shape, stride, stride, axes, pocketfft::BACKWARD, cellsF.data(), cellsF.data(), 1.f / static_cast<float>(size.x * size.y));

    for (int i{}; i < kernelF.size(); i++)
    {
        (*writePtr)[i] = (*cellsPtr)[i] + (1.f / updateFrequency) * growth(cellsF[i].real());
        (*writePtr)[i] = std::clamp((*writePtr)[i], 0.f, 1.f);
    }

    /*
    for (int i{}; i < cells1.size(); i++)
    {
        float neighbours{ getNeighbours(i, cellsPtr, texture, kernelF) };
        (*writePtr)[i] = (*cellsPtr)[i] + (1.f / updateFrequency) * growth(neighbours);
        (*writePtr)[i] = std::clamp((*writePtr)[i], 0.f, 1.f);
    }
    */

    cellsPtr = writePtr; //set the cellsPtr to whatever cells we just written to so other functions can read from it
}

#endif