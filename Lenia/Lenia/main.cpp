#include "customUtilities.h"

int main()
{
    //set up window
    sf::RenderWindow window(sf::VideoMode::getDesktopMode(), "Lenia", sf::State::Fullscreen);
    window.setFramerateLimit(120);

    sf::Texture texture;
    if (!texture.loadFromFile(pngFile))
    {
        std::cout << "Failed to load texture\n";
        std::exit(0);
    }

    sf::Sprite worldSpace(texture);
    worldSpace.setOrigin({ static_cast<float>(texture.getSize().x / 2), static_cast<float>(texture.getSize().y / 2) });

    sf::Vector2u windowSize{ window.getSize() };
    worldSpace.setPosition({ static_cast<float>(windowSize.x / 2), static_cast<float>(windowSize.y / 2) });

    sf::Vector2u textureSize{ texture.getSize() };

    float displayScale{ static_cast<float>(windowSize.y) / static_cast<float>(textureSize.x) };
    worldSpace.setScale({ displayScale, displayScale });

    unsigned int worldSize{ textureSize.x * textureSize.y };

    pocketfft::shape_t shape{ (size_t)textureSize.y, (size_t)textureSize.x };
    pocketfft::stride_t stride{ (ptrdiff_t)(textureSize.y * sizeof(std::complex<float>)), (ptrdiff_t)sizeof(std::complex<float>) };
    pocketfft::shape_t  axes{ 0, 1 };

    std::vector<std::complex<float>> kernelsF{};
    std::vector<std::complex<float>> convProduct(textureSize.x * textureSize.y, 0);
    std::vector<float> totalGrowth(textureSize.x * textureSize.y * creature.channels, 0);

    std::vector<std::uint8_t> pixels(textureSize.x * textureSize.y * 4, 255);
    std::vector<std::complex<float>> cells(textureSize.x * textureSize.y * creature.channels, 0);
    std::vector<std::complex<float>> cellsF(textureSize.x * textureSize.y * creature.channels, 0);
    std::vector<std::complex<float>>* cellsPtr{ &cells };

    //initialise Kernel
    for (const KernelParams& k : creature.kernels)
    {
        std::vector<std::complex<float>> kernelF(worldSize, 0);
        initialiseKernel(kernelF, textureSize, k);
        pocketfft::c2c(shape, stride, stride, axes, pocketfft::FORWARD, kernelF.data(), kernelF.data(), 1.0f); //use pocket fft for this one time at startup
        kernelsF.insert(kernelsF.end(), kernelF.begin(), kernelF.end());
    }

    //initialise cuda
    bool success{ InitCuda(textureSize.y, textureSize.x, creature.channels, creature.kernels.size(), kernelsF, creature) };
    if (success)
        std::cout << "INITCUDA: SUCCESS";
    else
    {
        std::cout << "INITCUDA: FAIL";
        useCuda = false;
    }

    placeCreature(*cellsPtr, textureSize);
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
        
        nextGeneration(cells, cellsF, cellsPtr, textureSize, convProduct, totalGrowth, kernelsF, shape, stride, axes);
        //the texture is always written with the pixels data on every frame
        paintPopulation(*cellsPtr, pixels);
        texture.update(pixels.data());
      
        window.display();
    }

    std::cout << "Goodbye!\n";
    cudaDestroy();
}