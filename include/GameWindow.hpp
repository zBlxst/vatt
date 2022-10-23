// -*- lsst-c++ -*-

#ifndef _GAME_WINDOW_HPP_
#define _GAME_WINDOW_HPP_

#include <SFML/Graphics.hpp>
#include "GameManager.hpp"
#include <thread>

class GameWindow : public sf::RenderWindow {

    private:
    GameManager *m_game;
    std::thread m_thread;
    void draw();

    public:
    GameWindow();
    void attachGame(GameManager *game);
    void detachGame();

};

#endif