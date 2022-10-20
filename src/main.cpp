// -*- lsst-c++ -*-
#include <SFML/Config.hpp>
#include <SFML/Graphics.hpp>
#include "Board.hpp"


int main()
{

    Board::loadAssets();

    sf::ContextSettings settings;
    settings.antialiasingLevel = 8.0;

    sf::VideoMode screen = sf::VideoMode::getDesktopMode();
    sf::VideoMode windowSize(screen.width *0.9, screen.height *0.9);
    sf::RenderWindow window(windowSize, "VATT", sf::Style::Close, settings);
   
    Board board;
    board.startGame();

    while (board.isAlive() && window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            switch (event.type){
                case sf::Event::Closed:
                    window.close();
                    break;
                case sf::Event::KeyPressed:
                    switch (event.key.code){
                        case sf::Keyboard::Space:
                            board.getPlayer(0).startJump(board);    
                            break;
                        case sf::Keyboard::Down:
                            board.getPlayer(0).startRoll(board);  
                            break;
                        case sf::Keyboard::Escape:
                            board.pauseOrResumeGame();
                            break;
                        default:
                            break;

                    }
                    break;
                case sf::Event::KeyReleased:
                    switch(event.key.code){
                        case sf::Keyboard::Space:                   
                            board.getPlayer(0).stopJump(board);
                            break;
                        case sf::Keyboard::Down:
                            board.getPlayer(0).stopRoll(board);  
                            break;
                        default:
                            break;
                    }
                    break;
                default:
                    break;

            }

        }
        
        board.draw(window);
        window.display();

    }

    board.stopGame();
    window.close();
    return 0;
}
