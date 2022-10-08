#ifndef _BOARD_VIEW_HPP_
#define _BOARD_VIEW_HPP_

#include <SFML/Graphics.hpp>
#include "../Controller/Platform.hpp"
#include "../Controller/Player.hpp"
#include "../Controller/Board.hpp"

void draw_board(sf::RenderWindow &window, Board board);

#endif