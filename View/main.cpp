#include <SFML/Graphics.hpp>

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
