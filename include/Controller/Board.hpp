#ifndef _BOARD_HPP_
#define _BOARD_HPP_

#include "Player.hpp"

class Board {
    private:
    Player m_player;
    int m_score;

    public:
    Board(int player_x, int player_y, int width, int height);

    int getScore(){
        return m_score;
    }
    Player getPlayer(){
        return m_player;
    }

};

#endif