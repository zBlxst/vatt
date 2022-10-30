// -*- lsst-c++ -*-

#include "GameWindow.hpp"
#include <unistd.h>

GameWindow::GameWindow() : m_input_enabled(true) {
    
    sf::ContextSettings settings;
    settings.antialiasingLevel = 8.0;

    sf::VideoMode screen = sf::VideoMode::getDesktopMode();
    sf::VideoMode windowSize(screen.width *0.9, screen.height *0.9);
   
    create(windowSize, "VATT", sf::Style::Close, settings);
}

void GameWindow::attachGame(GameManager &game, bool detachOnDefeat /* = true */,
                                                bool stopGameOnClose /* = true */){
    bool firstIter = true;
    
    m_game_attached = true;
    if(detachOnDefeat){
        game.addGameStoppedListener([this](GameManager &game) { this->detachGame(); });
    }
    while(m_game_attached) {
        if(game.isAlive()) {
            sf::Event event;
            while (pollEvent(event))
            {
                if(event.type == sf::Event::Closed){
                    if(stopGameOnClose){
                        game.stopGame();
                    }
                    detachGame();
                    close();
                    return;
                }else if(m_input_enabled) {
                    game.notifyEvent(event);
                }
            }
            game.draw(*this);
            display();
            usleep(100); 
        }
        if(firstIter){
            firstIter = false;
            onGameAttached(game);
        }
    }
}

void GameWindow::onGameAttached(GameManager &game) {
    if(m_auto_start_game){
        game.startGame();
    }
    for(const OnGameAttachedListener &listener : m_attached_listeners) {
        listener(*this, game);
    }
}

void GameWindow::detachGame() {
    m_game_attached = false;
}

bool GameWindow::isInputEnabled() const {
    return m_input_enabled;
}

void GameWindow::enableInput() {
    m_input_enabled = true;
}

void GameWindow::disableInput() {
    m_input_enabled = false;
}

void GameWindow::addOnGameAttachedListener(const OnGameAttachedListener& listener) {
    m_attached_listeners.push_back(listener);
}  

void GameWindow::setAutoStartAttachedGame(bool autoStart) {
    m_auto_start_game = autoStart;
}
bool GameWindow::getAutoStartAttachedGame() const {
    return m_auto_start_game;
}