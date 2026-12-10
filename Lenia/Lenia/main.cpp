#include "customUtilities.h"

int main()
{
    //set up window
    sf::RenderWindow window(sf::VideoMode::getDesktopMode(), "Lenia", sf::State::Fullscreen);
    window.setFramerateLimit(120);

    sf::Texture texture;
    if (!texture.loadFromFile("assets/65white.png"))
    {
        std::cout << "Failed to load texture\n";
        std::exit(0);
    }

    sf::Sprite worldSpace(texture);
    worldSpace.setOrigin({ static_cast<float>(texture.getSize().x / 2), static_cast<float>(texture.getSize().y / 2) });

    sf::Vector2u windowSize{ window.getSize() };
    worldSpace.setPosition({ static_cast<float>(windowSize.x / 2), static_cast<float>(windowSize.y / 2) });

    sf::Vector2u textureSize{ texture.getSize() };
   
    float scale{ static_cast<float>(windowSize.y) / static_cast<float>(textureSize.x) };
    worldSpace.setScale({ scale, scale });

    //intialise Kernel
    std::vector<float> kernel(textureSize.x * textureSize.y, 0);
    initialiseKernel(kernel, textureSize);

    for (int i{}; i < kernel.size(); i++)
    {
        if (i % textureSize.x == 0)
            std::cout << '\n';
        if (kernel[i] == 0)
            std::cout << "0 ";
        else
            std::cout << "1 ";
    }
    //std::exit(0);

    std::vector<std::complex<float>> kernelF(textureSize.x * textureSize.y, 0);
    complexConvertList(kernel, kernelF);

    pocketfft::shape_t shape{ (size_t)textureSize.y, (size_t)textureSize.x };
    pocketfft::stride_t stride{ (ptrdiff_t)(textureSize.y * sizeof(std::complex<float>)), (ptrdiff_t)sizeof(std::complex<float>) };
    pocketfft::shape_t  axes{ 0, 1 };

    pocketfft::c2c(shape, stride, stride, axes, pocketfft::FORWARD, kernelF.data(), kernelF.data(), 1.0f);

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

        window.clear(sf::Color::Black);
        window.draw(worldSpace);
        nextGeneration(cells1, cells2, cellsPtr, texture, kernelF, shape, stride, axes);
        //the texture is always written with the pixels data on every frame
        paintPopulation(*cellsPtr, pixels);
        texture.update(pixels.data());
        window.display();
    }
}