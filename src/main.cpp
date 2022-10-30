// -*- lsst-c++ -*-

#include <SFML/Graphics.hpp>
#include "GameManager.hpp"
#include "GameWindow.hpp"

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
    bool test_run = false;
    bool test_success = true;

    CommandLineParser parser;
    parser.parse(argc, argv);
    if(parser.isSet("jump")){
        test_run = true;
        TestJump test;
        test_success = test.runTest(window) && test_success;
    }
    if(parser.isSet("plat_gen")){
        test_run = true;
        TestPlatformGeneration test;
        test_success = test.runTest(window, parser.optValue("plat_gen", -1)) && test_success;
    }

    if(!test_run){
        std::cout << "No test specified. Usage: ./vatt_test <test1> [test2] ..." << std::endl;
    }
    
    window.close();
    return (test_run && test_success) ? 0 : 1;

#else
    GameManager board;
    window.attachGame(board);
    board.stopGame();
    window.close();
    return 0;
#endif
    
}
