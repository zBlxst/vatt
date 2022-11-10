// -*- lsst-c++ -*-
#ifndef _GAMEMANAGER_HPP_
#define _GAMEMANAGER_HPP_

#include "GraphicComponent.hpp"
#include "PlatformGenerator.hpp"
#include "TimeManager.hpp"
#include "menu/GameMenu.hpp"
#include <SFML/Graphics.hpp>
#include <functional>
#include <mutex>
#include <random>
#include <thread>
#include <vector>

class Player;
class Platform;

class GameManager {
public:
  typedef std::function<void(GameManager &)> OnGameQuitListener;
  typedef std::function<void(GameManager &)> OnGameOverListener;

private:
  class GameState {
    friend class GameManager;

  private:
    GameState(GameManager &manager, unsigned int seed = 0,
              unsigned int num_player = 1);

    unsigned int m_seed;
    double m_score = 0;
    bool m_alive = false;
    bool m_running = false;
#ifdef _TEST
    bool m_player_running = true;
#endif
    std::vector<Player> m_players;
    std::vector<Platform> m_platforms;
    std::default_random_engine m_random_generator;
    std::uniform_real_distribution<> m_real_distrib;
    std::thread m_looper;

    GameState &operator=(GameState &&state) {
      if (state.m_looper.joinable()) {
        throw std::logic_error(
            "Cannot assign a GameState after the game has been started");
      }
      m_seed = state.m_seed;
      m_score = state.m_score;
      m_alive = state.m_alive;
      m_running = state.m_running;
#ifdef _TEST
      m_player_running = state.m_player_running;
#endif
      m_players = std::move(state.m_players);
      m_platforms = std::move(state.m_platforms);
      m_random_generator = state.m_random_generator;
      m_real_distrib = state.m_real_distrib;
      return *this;
    }
  };

  GameState m_state;
  GameMenu m_menu;
  PlatformGenerator m_platform_generator;
  std::mutex m_plat_mutex;
  TimeManager m_time_manager;
  std::vector<OnGameQuitListener> m_game_quit_listeners;
  std::vector<OnGameOverListener> m_game_over_listeners;
  static sf::Font font;
  bool tick(double elapsed);
  void game_loop();

  bool needsPlatformCritical() const;
  void notifyKeyPressed(const sf::Keyboard::Key &);
  void notifyKeyReleased(const sf::Keyboard::Key &);

  void onGameQuit();
  void onGameStop();

  void drawAlive(sf::RenderWindow &window);
  void drawMenu(sf::RenderWindow &window);

  void initGame();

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
   * @param platform If provided, and the player is in collision with a
   * platform, the pointer will be assigned the collided platform.
   */
  bool isOnAPlatform(const Player &player, Platform *platform) const;
  /**
   * @brief Returns true if the player is colliding any of the platforms.
   *
   * @param platform If provided, and the player is in collision with a
   * platform, the pointer will be assigned the collided platform.
   */
  bool isCollidingPlatform(const Player &player, Platform *platform) const;

  void draw(sf::RenderWindow &window);

  double randDouble(double min, double max);

  bool needsNewPlatform() const;

  const Platform &getLastPlatform();

#ifdef _TEST
  void addPlatform(Platform &platform, bool should_jump, double t_0,
                   double T_p);
#else
  void addPlatform(Platform &platform);
#endif

  void resetGame(unsigned int seed = 0, unsigned int num_players = 1);
  void quitGame() noexcept;

  void startGame();
  void stopGame() noexcept;
  void pauseGame() noexcept;
  void resumeGame() noexcept;
  void pauseOrResumeGame() noexcept;

  bool isAlive();

  void notifyEvent(const sf::Event &);

  TimeManager &getTimeManager();
  void setTimeManager(const TimeManager &timeManager);

  void addGameQuitListener(const OnGameQuitListener &listener);
  void addGameOverListener(const OnGameOverListener &listener);
};

#include "Platform.hpp"
#include "Player.hpp"

#endif
