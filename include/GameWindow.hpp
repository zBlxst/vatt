// -*- lsst-c++ -*-

#ifndef _GAME_WINDOW_HPP_
#define _GAME_WINDOW_HPP_

#include <SFML/Graphics.hpp>
#include "GameManager.hpp"
#include <vector>
#include <functional>

class GameWindow : public sf::RenderWindow {
    public:
    typedef typename std::function<bool(GameWindow&, GameManager&)> OnGameAttachedListener;

    private:
    bool m_input_enabled = true;
    bool m_game_attached = false;
    bool m_auto_start_game = true;
    std::vector<OnGameAttachedListener> m_attached_listeners;

    void onGameAttached(GameManager &game);

    public:
    GameWindow();
    bool isInputEnabled() const;
    void enableInput();
    void disableInput();
    void attachGame(GameManager &game, bool detachOnGameStopped = true, bool stopGameOnClose = true);
    void detachGame();

    void addOnGameAttachedListener(const OnGameAttachedListener& listener);    

    void setAutoStartAttachedGame(bool autoStart);
    bool getAutoStartAttachedGame() const;

};

#endif