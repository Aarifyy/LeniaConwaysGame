#include <iostream>
#include <SFML/Graphics.hpp>
#include <string_view>
#include <vector>

class Grid
{
public:
    Grid(sf::Texture& blank, sf::Texture& filled, sf::RenderWindow& window, int row) :
        m_blankBoxTexture{ &blank }, m_filledBoxTexture{ &filled }, m_window{ &window }, m_rows{ row }, m_gridBone(m_rows*m_rows, 0), m_gridBoneWrite{ m_gridBone }
    {}

    //Draws the sprites that were initialised make sure Grid.initGrid() has been called before this or nothing will happen, this function does not clear the screen.
    void drawGrid() {
        initGrid();
        const sf::Vector2u screenSize{ m_window->getSize() };
        const int gridSize{ static_cast<int>(screenSize.y / 1.5) };
        sf::Vector2u position{ screenSize.x / 2 - gridSize / 2, screenSize.y / 2 - gridSize / 2 }; //top left position of the grid

        const float spriteScale{ static_cast<float>((screenSize.y / (1.5 * m_rows)) / 500) }; //scale the sprites down so they fit in a grid, size of texture should be 100x100
        const int spriteSize{ static_cast<int>(spriteScale * 500) };

        for (int i{}; i < m_rows; i++)
        {
            for (int j{}; j < m_rows; j++)
            {
                m_sprites[i * m_rows + j].setScale({ spriteScale, spriteScale });
                m_sprites[i * m_rows + j].setPosition({ static_cast<float>(position.x + i * spriteSize), static_cast<float>(position.y + j * spriteSize) });
                m_window->draw(m_sprites[i * m_rows + j]);
            }
        }
    }

    void setAlive(int x, int y)
    {
        m_gridBone[x + y * m_rows] = 1;
    }

    void setDead(int x, int y)
    {
        m_gridBone[x + y * m_rows] = 0;
    }

    int isAlive(int x, int y)
    {
        if (x + y * m_rows >= 0 && x + y * m_rows < m_rows * m_rows) {
            return m_gridBone[x + y * m_rows];
        }
        else {
            return 0;
        }
    }

    void tick()
    {
        m_gridBoneWrite = m_gridBone;
        for (int i{}; i < m_rows; i++)
        {
            for (int j{}; j < m_rows; j++)
            {
                //isAlive reads from m_gridBone, whilst writing happens on m_gridBoneWrite
                int neighbours = isAlive(i - 1, j - 1) + isAlive(i, j - 1) + isAlive(i + 1, j - 1) + isAlive(i - 1, j) + isAlive(i + 1, j) + isAlive(i - 1, j + 1) + isAlive(i, j + 1) + isAlive(i + 1, j + 1); //could do this a better way
                if (neighbours < 2)
                {
                    m_gridBoneWrite[i + j * m_rows] = 0;
                }
                else if (neighbours == 3) {
                    m_gridBoneWrite[i + j * m_rows] = 1;
                }
                else if (neighbours > 3) {
                    m_gridBoneWrite[i + j * m_rows] = 0;
                }
            }
        }
        m_gridBone = m_gridBoneWrite; //set gridBone to gridBoneWrite so the  initGrid() can read the new grid
    }

private:
    sf::Texture* m_blankBoxTexture;
    sf::Texture* m_filledBoxTexture;
    sf::RenderWindow* m_window;
    std::vector<sf::Sprite> m_sprites{};
    int m_rows{};
    std::vector<int> m_gridBone; //read off of this gridbone
    std::vector<int> m_gridBoneWrite; //write into this gridbone after every tick

    //Initialise the sprites with the correct texture and position them.
    void initGrid() {
        m_sprites.clear(); //empty the vector

        for (int i{}; i < m_rows; i++)
        {
            for (int j{}; j < m_rows; j++)
            {
                if (m_gridBone[i * m_rows + j] == 0)
                {
                    sf::Sprite blankBox(*m_blankBoxTexture);
                    m_sprites.push_back(blankBox);
                }
                else {
                    sf::Sprite filledBox(*m_filledBoxTexture);
                    m_sprites.push_back(filledBox);
                }
            }
        }
    }
};

int input(std::string_view inputRequest)
{
    std::cout << inputRequest;
    if (*typeid(std::cin.peek()).name() == 'i') {
        int x{};
        std::cin >> x;
        return x;
    }
    return -1;
}

int main()
{
    int rowCount{ input("enter a number of rows: ") };

    sf::Texture blankBoxTexture;
    if (!blankBoxTexture.loadFromFile("assets/whitebox.png"))
    {
        // failed: SFML also prints the reason to the console
        std::cout << "Failed Loading the image\n";
        std::abort();
    }

    sf::Texture filledBoxTexture;
    if (!filledBoxTexture.loadFromFile("assets/rhys.png"))
    {
        // failed: SFML also prints the reason to the console
        std::cout << "Failed Loading the image\n";
        std::abort();
    }

    sf::RenderWindow window(sf::VideoMode::getDesktopMode(), "Sprite Drawing!", sf::State::Fullscreen);
    window.setFramerateLimit(10);

    Grid grid{ blankBoxTexture, filledBoxTexture, window, rowCount };
    
    int startAlive{ input("enter a number of alive cells to start off with: ") };
    std::cout << "Enter " << startAlive << " coords for a cell to be alive in(in form x y, index starts at zero) : ";
    for (int i{}; i < startAlive; i++)
    {
        int x{};
        int y{};
        std::cin >> y;
        std::cin >> x;
        grid.setAlive(x, y);
    }


    for (int i{}; i < rowCount; i++)
    {
        sf::Sprite blankBox(blankBoxTexture);

    }

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

        }

        window.clear(sf::Color::White);
        grid.drawGrid();
        grid.tick();
        window.display();
    }
}