#include <iostream>
#include <cstdlib>
#include <math.h>
#include <algorithm>
#include <utility>
#include "customUtilities.h"
#include "Creatures.h"
#include <SFML/Graphics.hpp>

//------------------------CONSTANTS-------------------------------------------------------
//add a convolution with a kernal, size of k should always be (2r + 1)^2
const Creature& creature{ pattern().at("orbium") };
const int radius{ creature.R };
const int kernelSize{ (2 * radius + 1) * (2 * radius + 1) };
const float updateFrequency{ creature.T };
//Constant colours
constexpr std::uint8_t COLD_C[4]{ 68,1, 84, 255 };
constexpr std::uint8_t WARM_C[4]{ 253, 231, 36, 255 };
//----------------------------------------------------------------------------------------
std::vector<float> kernel(kernelSize, 0);

//bell shaped gaussian function
float bell(float x, float m, float s)
{
    return exp(-pow((x - m) / s, 2) / 2);
}

//mod, only exists because cpp % doesnt wrap -1 to b - 1
constexpr int mod(int a, int b) {
    const int r{ a % b };
    return r < 0 ? r + b : r;
}

//linearly interpolate the value of the start position to the end position, step is from 0 - 1
template<typename T>
constexpr T lerp(T start, T end, float step)
{
    step = std::clamp(step, 0.f, 1.f);
    return start + static_cast<T>(static_cast<float>(end - start) * step);
}

//function to normalise kernel
constexpr void initialiseKernel(std::vector<float>& arr)
{
    float sum{};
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
}

//edit a pixel in the texture
void editPixel(int px, int py, std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t alpha, std::vector<std::uint8_t>& pixels, sf::Texture& texture)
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
void randomisePopulation(std::vector<float>& cells)
{
    for (int i{}; i < cells.size(); i++)
    {
        cells[i] = static_cast<float>(rand()) / static_cast<float>(RAND_MAX); //random number 0 - 1
    }
}

//used to place a creature into the population
void placeCreature(std::vector<float>& cells, sf::Texture& texture)
{
    sf::Vector2f textureSize{ texture.getSize() };
    int x{};
    int y{};
    for (int i{}; i < creature.cells.size(); i++)
    {
        x = i % creature.width;
        y = i / creature.width;
        cells[x + y * static_cast<int>(textureSize.x)] = creature.cells[i];
    }
}

//paint the population onto the texture, the 
void paintPopulation(std::vector<float>& cells, std::vector<std::uint8_t>& pixels)
{
    const std::array<float, 3> cold_hsv{ RGBtoHSV(COLD_C[0], COLD_C[1], COLD_C[2]) };
    const std::array<float, 3> warm_hsv{ RGBtoHSV(WARM_C[0], WARM_C[1], WARM_C[2]) };
    //should be exaclty 4x the amount of values in pixels than in cells
    for (int i{}; i < cells.size(); i++)
    {
        float step{ cells[i] };
        std::array<float, 3> currentColourHSV{ lerp(cold_hsv[0], warm_hsv[0], step), lerp(cold_hsv[1], warm_hsv[1], step), lerp(cold_hsv[2], warm_hsv[2], step) };
        auto[red, green, blue]{ HSVtoRGB(currentColourHSV[0],currentColourHSV[1],currentColourHSV[2]) };


        pixels[4 * i] = red;
        pixels[4 * i + 1] = green;
        pixels[4 * i + 2] = blue;
        pixels[4 * i + 3] = 255;
    }
}


float getNeighbours(int index, std::vector<float>* cellsPtr, sf::Texture& texture)
{
    sf::Vector2f size{ texture.getSize() };
    const int length{ static_cast<int>(size.x) };
    const int height{ static_cast<int>(size.y) };
    //convert to 2D rather than 1D to allow wrapping of cells so its practically in an "infinite" space
    const int x{ index % length };
    const int y{ index / length };
    /*
    float neighbours{ cells[(mod( y - 1, height) * length) + mod( x - 1, length)] + cells[(mod( y - 1, height) * length) + x] + cells[(mod( y - 1, height) * length) + mod( x + 1, length)]
                 + cells[(y * length) + mod( x - 1, length)] + cells[(y * length) + mod( x + 1, length)]
                 + cells[(mod( y + 1, height) * length) + mod( x - 1, length)] + cells[(mod( y + 1, height) * length) + x] + cells[(mod( y + 1, height) * length) + mod( x + 1, length)] };
    */
    //Replaced with convolution with a kernal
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
float growth(float neighbours) 
{
    //return 0 + (neighbours == 3.f) - ((neighbours < 2.f) || (neighbours > 3.f));
    return bell(neighbours, creature.m, creature.s) * 2 - 1;
}

void nextGeneration(std::vector<float>& cells1, std::vector<float>& cells2, std::vector<float>*& cellsPtr, sf::Texture& texture)
{
    //whatever vector is being pointed at in cellsPtr is the one we want to read from so write to the other
    std::vector<float>* writePtr{ nullptr };
    if (&cells1 == cellsPtr)
        writePtr = &cells2;
    else
        writePtr = &cells1;

    for (int i{}; i < cells1.size(); i++)
    {
        float neighbours{ getNeighbours(i, cellsPtr, texture) };
        (*writePtr)[i] = (*cellsPtr)[i] +  (1.f/updateFrequency) * growth(neighbours);
        (*writePtr)[i] = std::clamp((*writePtr)[i], 0.f, 1.f);
    }

    cellsPtr = writePtr; //set the cellsPtr to whatever cells we just written to so other functions can read from it
}

int main()
{
    //normlaise Kernel
    initialiseKernel(kernel);
    

    //set up window
    sf::RenderWindow window(sf::VideoMode::getDesktopMode(), "Lenia", sf::State::Fullscreen);
    window.setFramerateLimit(120);

    sf::Texture texture;
    if (!texture.loadFromFile("assets/65white.png"))
    {
        std::cout << "Failed to load texture\n";
        std::abort();
    }

    sf::Sprite worldSpace(texture);
    worldSpace.setOrigin({ static_cast<float>(texture.getSize().x / 2), static_cast<float>(texture.getSize().y / 2) });

    sf::Vector2u windowSize{ window.getSize() };
    worldSpace.setPosition({ static_cast<float>(windowSize.x / 2), static_cast<float>(windowSize.y / 2) });

    sf::Vector2u textureSize{ texture.getSize() };
   
    float scale{ static_cast<float>(windowSize.y) / static_cast<float>(textureSize.x) };
    worldSpace.setScale({ scale, scale });

    //sf::Vector2i topLeft{ static_cast<int>((windowSize.x / 2) - (textureSize.x / 2) * scale), static_cast<int>((windowSize.y / 2) - (textureSize.y / 2) * scale) };
    //sf::Vector2i bottomRight{ topLeft + sf::Vector2i(static_cast<int>(textureSize.x * scale), static_cast<int>(textureSize.y * scale)) };

    std::vector<std::uint8_t> pixels( textureSize.x * textureSize.y * 4, 255);

    std::vector<float> cells1(textureSize.x * textureSize.y, 0); //uses float for lenia
    std::vector<float> cells2(textureSize.x * textureSize.y, 0); //introduced this so instead of copying cells to another vector and then editing that vector and then copying it back to cells is more demanding
    std::vector<float>* cellsPtr{ &cells1 };

    //randomisePopulation(*cellsPtr);
    placeCreature(*cellsPtr, texture);
    paintPopulation(*cellsPtr, pixels);
    texture.update(pixels.data());

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        //sf::Vector2i localPosition{ sf::Mouse::getPosition(window) - topLeft };
        //sf::Vector2f standardPosition { static_cast<float>(localPosition.x) / static_cast<float>(bottomRight.x - topLeft.x), static_cast<float>(localPosition.y) / static_cast<float>(bottomRight.y - topLeft.y) };
        //int px = static_cast<int>(standardPosition.x * textureSize.x);
        //int py = static_cast<int>(standardPosition.y * textureSize.y);
        //std::cout << "Standard Pos: (" << standardPosition.x << ", " << standardPosition.y << ") PixelIndex: " << pixelIndex << "\n";

        window.clear(sf::Color::Black);
        window.draw(worldSpace);
        nextGeneration(cells1, cells2, cellsPtr, texture);
        //the texture is always written with the pixels data on every frame
        paintPopulation(*cellsPtr, pixels);
        texture.update(pixels.data());
        window.display();
    }
}