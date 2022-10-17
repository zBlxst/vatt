// -*- lsst-c++ -*-

#ifndef _BOARD_HPP_
#define _BOARD_HPP_

#include <SFML/Graphics.hpp>
#include <vector>
#include <math.h>
#include "PlatformGenerator.hpp"

class Player;
class Platform;

class Board {
    private:   
    double m_score;
    std::vector<Player> m_players;
    std::vector<Platform> m_platforms;
    PlatformGenerator m_platform_generator;
    void addPlatform(Platform &platform);
    static sf::Font font;
    static sf::Texture background_texture;
    sf::Sprite m_backgroundSprite;
    sf::Sprite getBackgroundSprite(sf::RenderWindow &window);

    bool needsPlatformCritical() const;

    public:
    
    Board(unsigned int seed, unsigned int num_player = 1);
    ~Board();

    static void loadAssets();

    /**
     * @brief Screen-independent width of the game.
     */
    static const int TOTAL_HORIZONTAL_DIV = 1800;
    /**
     * @brief Screen-independent height of the game.
     */
    static const int TOTAL_VERTICAL_DIV = 1000;

    static double constexpr PLAYER_WIDTH = TOTAL_HORIZONTAL_DIV / 30.0;
    static double constexpr PLAYER_HEIGHT = TOTAL_VERTICAL_DIV / 10.0;

    /**
     * @brief Unit: vertical div per second^2
     * 
     */
    static double constexpr GRAVITY_ACCELERATION = TOTAL_VERTICAL_DIV / 2.0;

    /**
     * @brief Margin between the top of a platform and the bottom of a player lying on it.
     * Unit: vertical div (screen independent).
     */
    static double constexpr FLOOR_POSITION = 0.01;

    /**
     * @brief Returns the speed of the game, in horizontal-div-per-second
     */
    double getGameSpeed() const {
        //10 seconds for the right-most point of the screen to disappear on the left.
        return (1 + log(m_score / 50 + 1)) * TOTAL_HORIZONTAL_DIV / 10.0; //TODO: increase with score
    }

    double getScore() const {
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
    bool isOnAPlatform(const Player &player, Platform *platform) const;
    /**
     * @brief Returns true if the player is colliding any of the platforms.
     * 
     * @param platform If provided, and the player is in collision with a platform,
     * the pointer will be assigned the collided platform.
    */
    bool isCollidingPlatform(const Player &player, Platform *platform) const;

    void draw(sf::RenderWindow &window);

    double randDouble(double min, double max, int precision=3);

    bool needsNewPlatform() const;
    
    const Platform &getLastPlatform() const;
    
    void addPlatform(const Platform &platform);

};

#include "Player.hpp"
#include "Platform.hpp"

#endif