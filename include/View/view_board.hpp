// -*- lsst-c++ -*-

#ifndef _BOARD_VIEW_HPP_
#define _BOARD_VIEW_HPP_

#include <SFML/Graphics.hpp>
#include "Platform.hpp"
#include "Player.hpp"
#include "Board.hpp"
#include "Hitbox.hpp"

void draw_board(sf::RenderWindow &window, Board board);

#endif