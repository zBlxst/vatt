// -*- lsst-c++ -*-

#ifndef _BOARD_HPP_
#define _BOARD_HPP_

#include <vector>
#include <math.h>
#include "Player.hpp"
#include "Platform.hpp"

class Player;
class Platform;

class Board {
    private:   
    float m_score;
    std::vector<Player> m_players;
    std::vector<Platform> m_platforms;
    void addPlatform(Platform &platform);
    static sf::Font font;
    static sf::Texture background_texture;
    sf::Sprite m_backgroundSprite;
    sf::Sprite getBackgroundSprite(sf::RenderWindow &window);

    public:
    
    Board(unsigned int seed, unsigned int num_player = 1);

    static void loadAssets();

    /**
     * @brief Screen-independent width of the game.
     */
    static const int TOTAL_HORIZONTAL_DIV = 1800;
    /**
     * @brief Screen-independent height of the game.
     */
    static const int TOTAL_VERTICAL_DIV = 1000;

    static float constexpr GRAVITY_ACCELERATION = (float)TOTAL_VERTICAL_DIV / 2.0;

    static float constexpr FLOOR_POSITION = 0.01;

    /**
     * @brief Returns the speed of the game, in horizontal-div-per-second
     * 
     * @return float 
     */
    float getGameSpeed(){
        //10 seconds for the right-most point of the screen to disappear on the left.
        return (1 + log(m_score / 50 + 1)) * TOTAL_HORIZONTAL_DIV / 10.0; //TODO: increase with score
    }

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

    Player &getPlayer(int id);
    /**
     * @brief Returns true if the player is lying on a platform,
     * false if they are falling or in the air.
     * @param platform If provided, and the player is in collision with a platform,
     * the pointer will be assigned the collided platform.
    */
    bool isOnAPlatform(Player &player, Platform *platform);
    /**
     * @brief Returns true if the player is colliding any of the platforms.
     * 
     * @param platform If provided, and the player is in collision with a platform,
     * the pointer will be assigned the collided platform.
    */
    bool isCollidingPlatform(Player &player, Platform *platform);

    void draw(sf::RenderWindow &window);

};

#endif