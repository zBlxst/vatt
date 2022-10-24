// -*- lsst-c++ -*-
#include <SFML/Config.hpp>
#include <SFML/Graphics.hpp>
#include "GameManager.hpp"
#include "GameWindow.hpp"

#define _KEEP_OPEN

#ifdef _TEST
#include <iostream>
#include "tests/CommandLineParser.hpp"
#include "tests/TestPlatformGeneration.hpp"
#include "tests/TestJump.hpp"

int main(int argc, char *argv[])
#else
int main()
#endif
{

    GameManager::loadAssets();
    GameWindow window;

#ifdef _TEST
    CommandLineParser parser;
    parser.parse(argc, argv);
    if(parser.isSet("jump")){
        TestJump test;
        test.runTest(window);
    }
    if(parser.isSet("plat_gen")){
        TestPlatformGeneration test;
        test.runTest(window, parser.optValue("plat_gen", -1));
    }
#else
    GameManager board;
    window.attachGame(&board);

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

    }
    
    board.stopGame();

#ifdef _KEEP_OPEN
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if(event.type == sf::Event::Closed){
                window.close();
            }
        }
    }
#endif

#endif

    window.detachGame();
    window.close();
    return 0;
}
