#include <iostream>
#include <cstdlib>
#include <math.h>
#include <algorithm>
#include <SFML/Graphics.hpp>


//add a convolution with a kernal, size of k should always be (2r + 1)^2
int radius{ 5 };
//std::vector<float> kernel = { 1.f,1.f,1.f,1.f,0.f,1.f,1.f,1.f,1.f };
std::vector<float> kernel((2 * radius + 1) * (2 * radius + 1), 1.f);

//mod, only exists because cpp % doesnt wrap -1 to b - 1
constexpr int mod(int a, int b) {
    int r = a % b;
    return r < 0 ? r + b : r;
}

//edit a pixel in the texture
void editPixel(int px, int py, std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t alpha, std::vector<std::uint8_t>& pixels, sf::Texture& texture)
{
    sf::Vector2f textureSize{ texture.getSize() };
    if (px >= 0 && px < (int)textureSize.x && py >= 0 && py < (int)textureSize.y
        && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
    {
        int i = (py * textureSize.x + px) * 4;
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
        cells[i] = rand() % 2; //random number 0 or 1, for now its just dead and alive
    }
}

//paint the population onto the texture, the 
void paintPopulation(std::vector<float>& cells, std::vector<std::uint8_t>& pixels)
{
    //should be exaclty 4x the amount of values in pixels than in cells
    for (int i{}; i < cells.size(); i++)
    {
        if (cells[i] == 1.0f)
        {
            pixels[4 * i] = 255; //makes it greyish
            pixels[4 * i + 1] = 255;
            pixels[4 * i + 2] = 255;
            pixels[4 * i + 3] = 30;
        }
        else {
            pixels[4 * i] = 255; //makes it white
            pixels[4 * i + 1] = 255;
            pixels[4 * i + 2] = 255;
            pixels[4 * i + 3] = 255;
        }
    }
}


float getNeighbours(int index, std::vector<float>& cells, sf::Texture& texture)
{
    sf::Vector2f size{ texture.getSize() };
    int length{ static_cast<int>(size.x) };
    int height{ static_cast<int>(size.y) };
    //convert to 2D rather than 1D to allow wrapping of cells so its practically in an "infinite" space
    int x{ index % length };
    int y{ index / length };
    /*
    float neighbours{ cells[(mod( y - 1, height) * length) + mod( x - 1, length)] + cells[(mod( y - 1, height) * length) + x] + cells[(mod( y - 1, height) * length) + mod( x + 1, length)]
                 + cells[(y * length) + mod( x - 1, length)] + cells[(y * length) + mod( x + 1, length)]
                 + cells[(mod( y + 1, height) * length) + mod( x - 1, length)] + cells[(mod( y + 1, height) * length) + x] + cells[(mod( y + 1, height) * length) + mod( x + 1, length)] };
    */
    //Replaced with convolution with a kernal
    float neighbours{};
    int kernalDim{ 2 * radius + 1 };
    for (int i{}; i < kernel.size(); i++)
    {
        int xoffset{ (i % kernalDim) - radius }; //find offset for current value
        int yoffset{ (i / kernalDim) - radius };
        neighbours += kernel[i] * cells[mod(y + yoffset, height) * length + mod(x + xoffset, length)];
    }

    return neighbours;
}

//incremental update with growth
float growth(float neighbours) 
{
    //return 0 + (neighbours == 3.f) - ((neighbours < 2.f) || (neighbours > 3.f));
    return 0 + (neighbours >= 34.f && neighbours <= 46.f) - ((neighbours < 34.f || neighbours > 58.f));
}

void nextGeneration(std::vector<float>& cells, sf::Texture& texture)
{
    std::vector<float> write{cells};
    for (int i{}; i < cells.size(); i++)
    {
        float neighbours{ getNeighbours(i, cells, texture) };
        /* 
        if (neighbours < 2.f) {
            write[i] = 0.f;
        }
        else if (neighbours == 3.f) {
            write[i] = 1.f;
        }
        else if (neighbours > 3.f) {
            write[i] = 0;
        }
        */
        write[i] += growth(neighbours);
        write[i] = std::clamp(write[i], 0.f, 1.f);
    }

    cells = write;
}

int main()
{
    sf::RenderWindow window(sf::VideoMode::getDesktopMode(), "Lenia", sf::State::Fullscreen);
    window.setFramerateLimit(60);

    sf::Texture texture;
    if (!texture.loadFromFile("assets/256white.png"))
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

    std::vector<float> cells(textureSize.x * textureSize.y, 0); //uses float for lenia
    randomisePopulation(cells);
    paintPopulation(cells, pixels);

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
        nextGeneration(cells, texture);
        //the texture is always written with the pixels data on every frame
        paintPopulation(cells, pixels);
        texture.update(pixels.data());
        window.display();
    }
}