// -*- lsst-c++ -*-

#ifndef _GAMEMANAGER_HPP_
#define _GAMEMANAGER_HPP_

#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include "PlatformGenerator.hpp"
#include "TimeManager.hpp"
#include <thread>
#include <mutex>
#include <functional>
#include "GraphicComponent.hpp"

class Player;
class Platform;

class GameManager {
    public:
    typedef std::function<void(GameManager&)> OnGameStoppedListener;

    private:   
    double m_score = 0;
    bool m_alive = false;
    bool m_running = false;
#ifdef _TEST
    bool m_player_running = true;
#endif
    std::mutex m_plat_mutex;
    TimeManager m_time_manager;
    std::vector<Player> m_players;
    std::vector<Platform> m_platforms;
    std::vector<OnGameStoppedListener> m_game_stop_listeners;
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

    void onGameStopped();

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
     * @brief Returns the speed of the game, in horizontal-div-per-second
     */
    double getGameSpeed() const;

#ifdef _TEST
    void stopRunning();
#endif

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
    
    const Platform &getLastPlatform();
    
#ifdef _TEST
    void addPlatform(Platform &platform, bool should_jump, double t_0, double T_p);
#else
    void addPlatform(Platform &platform);
#endif

    void startGame();
    void stopGame() noexcept;
    void pauseGame() noexcept;
    void resumeGame() noexcept;
    void pauseOrResumeGame() noexcept;

    bool isAlive();

    void notifyEvent(const sf::Event &);

    TimeManager &getTimeManager();
    void setTimeManager(const TimeManager &timeManager);

    void addGameStoppedListener(const OnGameStoppedListener &listener);

};

#include "Player.hpp"
#include "Platform.hpp"

#endif