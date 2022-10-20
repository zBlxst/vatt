// -*- lsst-c++ -*-

#ifndef _BOARD_HPP_
#define _BOARD_HPP_

#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include "PlatformGenerator.hpp"
#include <thread>

class Player;
class Platform;

class GameManager {
    private:   
    double m_score;
    bool m_alive;
    bool m_running;
    std::vector<Player> m_players;
    std::vector<Platform> m_platforms;
    std::default_random_engine m_random_generator;    
    std::uniform_real_distribution<> m_real_distrib;
    PlatformGenerator m_platform_generator;
    std::thread m_looper;
    static sf::Font font;
    static sf::Texture background_texture;
    sf::Sprite m_backgroundSprite;
    sf::Sprite getBackgroundSprite(sf::RenderWindow &window);
    bool tick(double elapsed);
    void game_loop();


    bool needsPlatformCritical() const;
    void notifyKeyPressed(const sf::Keyboard::Key &);
    void notifyKeyReleased(const sf::Keyboard::Key &);

    public:
    
    GameManager(unsigned int seed = 0, unsigned int num_player = 1);
    ~GameManager();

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
    double getGameSpeed() const;

    double getScore() const;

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

    double randDouble(double min, double max);

    bool needsNewPlatform() const;
    
    const Platform &getLastPlatform() const;
    
    void addPlatform(const Platform &platform);

    void startGame();
    void stopGame();
    void pauseGame();
    void resumeGame();
    void pauseOrResumeGame();

    bool isAlive();

    void notifyEvent(const sf::Event &);

};

#include "Player.hpp"
#include "Platform.hpp"

#endif