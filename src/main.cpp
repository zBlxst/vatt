// -*- lsst-c++ -*-
#include <SFML/Config.hpp>
#include <SFML/Graphics.hpp>
#include <thread>
#include <chrono>
#include "Board.hpp"
#include <iostream>
#include <time.h>

bool should_run = true;

void game_loop(Board *board){
    auto last_tick = std::chrono::system_clock::now();
    while(should_run){  
        auto cur_time = std::chrono::system_clock::now();
        std::chrono::duration<double> elapsed = cur_time - last_tick;
        if(!board->tick(elapsed.count())){
            std::cout << "Lost the game" << std::endl;
            should_run = false;
        }
        last_tick = cur_time;
    }
}

void loadAssets(){
    Board::loadAssets();
    Platform::loadAssets();
    Player player(50, 50, 50, 100);
}

int main()
{ 
    loadAssets();

    sf::ContextSettings settings;
    settings.antialiasingLevel = 16.0;

    sf::VideoMode screen = sf::VideoMode::getDesktopMode();
    sf::VideoMode windowSize(screen.width *0.9, screen.height *0.9);
    sf::RenderWindow window(windowSize, "VATT", sf::Style::Close, settings);
   
    auto now = std::chrono::system_clock::now().time_since_epoch();
    unsigned int seed = (int)std::chrono::duration_cast<std::chrono::seconds>(now).count();
#ifdef _DEBUG
    std::cout << "seed" << seed << std::endl;
#endif
    Board board(seed);

    std::thread looper (game_loop, &board);

    while (should_run && window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            switch (event.type){
                case sf::Event::Closed:
                    should_run = false;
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

    window.close();
    looper.join();
    return 0;
}
