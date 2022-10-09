#include <SFML/Graphics.hpp>
#include <thread>
#include <chrono>
#include "Board.hpp"
#include "view_board.hpp"
#include "Platform.hpp"
#include <unistd.h>
#include <math.h> 
#include <iostream>

bool should_run = true;

void game_loop(Board *board){
    auto last_tick = std::chrono::system_clock::now();
    while(should_run){  
        auto cur_time = std::chrono::system_clock::now();
        std::chrono::duration<double> elapsed = cur_time - last_tick;
        if(!board->tick(elapsed.count())){
            std::cout << "Lost the game";
            should_run = false;
        }
        last_tick = cur_time;
    }
}

int main()
{

    sf::ContextSettings settings;
    settings.antialiasingLevel = 8.0;

    sf::VideoMode screen = sf::VideoMode::getDesktopMode();
    sf::VideoMode windowSize(screen.width *0.9, screen.height *0.9);
    sf::RenderWindow window(windowSize, "VATT", sf::Style::Close, settings);

    Board board(windowSize.width, windowSize.height);

    std::thread looper (game_loop, &board);

    //In seconds
    const float max_jump_load_time = 2;
    bool load_jump;
    std::chrono::_V2::system_clock::time_point jump_load_start;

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
                    if (event.key.code == sf::Keyboard::Space){
                        if(!load_jump){
                            load_jump = true;
                            jump_load_start = std::chrono::system_clock::now();   
                        }     
                    }
                    break;
                case sf::Event::KeyReleased:
                    if (event.key.code == sf::Keyboard::Space){
                        auto cur_time = std::chrono::system_clock::now();
                        double elapsed = (cur_time - jump_load_start).count();
                        float jump_power = pow(std::min(1.0, elapsed / max_jump_load_time), 1.5);      
                        board.getPlayer().jump(jump_power);
                        load_jump = false;
                    }
                    break;
                default:
                    break;

            }

        }
        
        draw_board(window, board);
        window.display();

    }

    window.close();
    looper.join();
    return 0;
}
