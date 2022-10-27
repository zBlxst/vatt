// -*- lsst-c++ -*-

#include "GameWindow.hpp"
#include <unistd.h>


GameWindow::GameWindow(){
    
    sf::ContextSettings settings;
    settings.antialiasingLevel = 8.0;

    sf::VideoMode screen = sf::VideoMode::getDesktopMode();
    sf::VideoMode windowSize(screen.width *0.9, screen.height *0.9);
   
    create(windowSize, "VATT", sf::Style::Close, settings);
}    

void GameWindow::attachGame(GameManager *game){
    if(m_game != NULL){
        detachGame();
    }
    m_game = game;
    setActive(false);
    m_thread = std::thread([this]() { this->draw();});
    setActive(false);
}

void GameWindow::draw(){
    while(m_game != NULL){
        m_game->draw(*this);
        display();
        usleep(100);
    }
    setActive(false);
}

void GameWindow::detachGame(){
    m_game = NULL;
    if(m_thread.joinable()){
        m_thread.join();
    }
}