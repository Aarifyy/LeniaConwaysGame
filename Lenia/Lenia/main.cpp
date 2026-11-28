#include <iostream>
#include <algorithm>
#include <math.h>
#include <SFML/Graphics.hpp>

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

    sf::Vector2i topLeft{ static_cast<int>((windowSize.x / 2) - (textureSize.x / 2) * scale), static_cast<int>((windowSize.y / 2) - (textureSize.y / 2) * scale) };
    sf::Vector2i bottomRight{ topLeft + sf::Vector2i(static_cast<int>(textureSize.x * scale), static_cast<int>(textureSize.y * scale)) };

    std::vector<std::uint8_t> pixels( textureSize.x * textureSize.y * 4, 100);
    texture.update(pixels.data());

    std::cout << texture.getSize().x << ", " << texture.getSize().y << '\n';

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        sf::Vector2i localPosition{ sf::Mouse::getPosition(window) - topLeft };
        sf::Vector2f standardPosition { static_cast<float>(localPosition.x) / static_cast<float>(bottomRight.x - topLeft.x), static_cast<float>(localPosition.y) / static_cast<float>(bottomRight.y - topLeft.y) };
        int px = static_cast<int>(standardPosition.x * textureSize.x);
        int py = static_cast<int>(standardPosition.y * textureSize.y);
        //std::cout << "Standard Pos: (" << standardPosition.x << ", " << standardPosition.y << ") PixelIndex: " << pixelIndex << "\n";
        if (px >= 0 && px < (int)textureSize.x && py >= 0 && py < (int)textureSize.y
            && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
        {
            int i = (py * textureSize.x + px) * 4;
            pixels[i] = 255;
            pixels[i + 1] = 0;
            pixels[i + 2] = 0;
            pixels[i + 3] = 255;   // alpha
        }


        window.clear(sf::Color::Black);
        window.draw(worldSpace);
        texture.update(pixels.data());
        window.display();
    }
}