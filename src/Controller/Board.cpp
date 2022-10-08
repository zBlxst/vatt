#include "Board.hpp"

Board::Board(int player_x, int player_y, int player_width, int player_height) :
    m_player(Player(player_x, player_y, player_width, player_height)),
    m_score(0)
{}