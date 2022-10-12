// -*- lsst-c++ -*-

#ifndef _BOARD_HPP_
#define _BOARD_HPP_

#include <cmath>
#include "Player.hpp"
#include "Platform.hpp"

class Board {
    private:   
    float m_score;

    public:
    
    /**
     * @brief Returns the speed of the game, in horizontal-div-per-second
     * 
     * @return float 
     */
    float getGameSpeed(){
        //10 seconds for the right-most point of the screen to disappear on the left.
        return (1 + log(m_score / 50 + 1)) * TOTAL_HORIZONTAL_DIV / 10.0; //TODO: increase with score
    }

    /**
     * @brief Screen-independent width of the game.
     */
    static const int TOTAL_HORIZONTAL_DIV = 1800;
    /**
     * @brief Screen-independent height of the game.
     */
    static const int TOTAL_VERTICAL_DIV = 1000;

    static float constexpr GRAVITY_ACCELERATION = (float)TOTAL_VERTICAL_DIV / 2.0;

    Board(unsigned int seed, unsigned int num_player = 1);

    float getScore(){
        return m_score;
    }

    /**
     * @brief Updates the game
     * 
     * @param elapsed 
     * @return true if the game may continue
     * @return false if the player has lost 
     */
    bool tick(double elapsed);

};

#endif