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
    sf::CircleShape shape(50.f);
    shape.setFillColor(sf::Color::Green);
    shape.setPosition(10, 10);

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

    sf::RenderWindow window(sf::VideoMode(500, 500), "VATT");

    Board board(20, 10, 50, 50);
    Platform test_platform(20, 0, 200, 10);
    Platform test_platform2(270, 300, 100, 10);
  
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
