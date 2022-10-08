#include <SFML/Graphics.hpp>
#include "../Controller/Board.hpp"
#include "view_board.hpp"
#include "../Controller/Platform.hpp"

int main_old()
{

    sf::Texture test_texture;
    test_texture.loadFromFile("assets/test_image.jpg");
    sf::Sprite test_sprite;
    test_sprite.setTexture(test_texture);

    sf::RenderWindow window(sf::VideoMode(500, 500), "SFML works!");

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear();
        window.draw(test_sprite);
        window.display();
    }

    return 0;
}

int main()
{
    sf::VideoMode screen = sf::VideoMode::getDesktopMode();
    sf::VideoMode windowSize(screen.width *0.9, screen.height *0.9);
    sf::RenderWindow window(windowSize, "VATT");

    int player_width = windowSize.width / 30, player_height = windowSize.height / 10;
    int player_start_Y = windowSize.height * 0.9 - player_height;

    Board board(20, player_start_Y, player_width, player_height);

    //TODO: generate random platforms
    Platform test_platform(20, player_start_Y + player_height, windowSize.width / 3, 20);
    Platform test_platform2(3 * windowSize.width / 4, windowSize.height / 2, windowSize.width / 4, 20);
  
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        
        draw_board(window, board);
        window.display();

    }

    return 0;
}
