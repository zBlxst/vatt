#ifndef _BOARD_HPP_
#define _BOARD_HPP_

#include "Player.hpp"
#include "Platform.hpp"

class Board {
    private:
    int player_width, player_height,
    player_x, player_start_y;
    
    Player m_player;
    double m_score;
    int m_width;
    int m_height;

    /**
     * @brief Returns the speed of the game, in horizontal-div-per-second
     * 
     * @return float 
     */
    float getGameSpeed(){
        return 10; //TODO: increase with score
    }

    public:

    /**
     * @brief Nombre de divisions horizontales du jeu.
     * Unité arbitraire. Utilisé pour la mise à l'échelle.
     * 
     */
    static const int TOTAL_HORIZONTAL_DIV = 100;
    /**
     * @brief Nombre de divisions verticales du jeu.
     * Unité arbitraire. Utilisé pour la mise à l'échelle.
     */
    static const int TOTAL_VERTICAL_DIV = 10;

    Board(int width, int height);

    float pixelsPerHorizontalDiv() {
        return (float) m_width / TOTAL_HORIZONTAL_DIV;
    }
      float pixelsPerVerticalDiv() {
        return (float) m_height / TOTAL_VERTICAL_DIV;
    }

    int getScore(){
        return (int) m_score;
    }

    Player &getPlayer(){
        return m_player;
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