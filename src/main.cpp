// -*- lsst-c++ -*-
#include <SFML/Config.hpp>
#include <SFML/Graphics.hpp>
#include "GameManager.hpp"


int main()
{

    GameManager::loadAssets();

    sf::ContextSettings settings;
    settings.antialiasingLevel = 8.0;

    sf::VideoMode screen = sf::VideoMode::getDesktopMode();
    sf::VideoMode windowSize(screen.width *0.9, screen.height *0.9);
    sf::RenderWindow window(windowSize, "VATT", sf::Style::Close, settings);
   
    GameManager board;
    board.startGame();

    while (board.isAlive() && window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if(event.type == sf::Event::Closed){
                window.close();
            }else{
                board.notifyEvent(event);
            }
        }
        
        board.draw(window);
        window.display();

    }

    board.stopGame();
    window.close();
    return 0;
}
