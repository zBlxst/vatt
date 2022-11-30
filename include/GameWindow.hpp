// -*- lsst-c++ -*-

#ifndef _GAME_WINDOW_HPP_
#define _GAME_WINDOW_HPP_

#include "GameManager.hpp"
#include <SFML/Graphics.hpp>
#include <functional>
#include <vector>

/**
 * A utility RenderWindow to display the game automatically.
 */
class GameWindow : public sf::RenderWindow {

public:
  GameWindow();
};

#endif
