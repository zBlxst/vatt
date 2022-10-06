#include <SFML/Graphics.hpp>
#include <iostream>
#include "../Controller/hitbox.hpp"

int main()
{

    sf::Texture test_texture;
    test_texture.loadFromFile("assets/test_image.jpg");
    sf::Sprite test_sprite;
    test_sprite.setTexture(test_texture);

    sf::RenderWindow window(sf::VideoMode(500, 500), "SFML works!");
    sf::CircleShape shape(50.f);
    shape.setFillColor(sf::Color::Green);
    shape.setPosition(10, 10);


        window.clear();
        window.draw(test_sprite);
        window.display();
    }

    return 0;
}