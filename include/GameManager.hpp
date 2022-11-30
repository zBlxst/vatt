// -*- lsst-c++ -*-
#ifndef _GAMEMANAGER_HPP_
#define _GAMEMANAGER_HPP_

#include "Coin.hpp"
#include "GraphicComponent.hpp"
#include "OptionalRef.hpp"
#include "Session.hpp"
#include "TimeManager.hpp"
#include "generators/MapGenerator.hpp"
#include "menu/GameMenu.hpp"
#include <SFML/Graphics.hpp>
#include <functional>
#include <mutex>
#include <random>
#include <vector>

class Player;
class Platform;

/**
 * A wrapper for the game.
 *
 * Note on coordinates:
 * The size of the game is independent of the size of the display screen.
 * All physical objects should use coordinates in game unit.
 * The conversion to screen unit should be done at display time only.
 */
class GameManager {
public:
  typedef std::function<void(GameManager &)> OnGameQuitListener;
  typedef std::function<void(GameManager &)> OnGameOverListener;

private:
  /**
   * This class contains the state of the current game.
   */
  class GameState {
    friend class GameManager;

  private:
    GameState(GameManager &manager, unsigned int seed = 0,
              unsigned int num_player = 1);

    unsigned int m_seed;
    TimePoint m_last_update;
    double m_score = 0;
    bool m_alive = false;
    bool m_running = false;
#ifdef _TEST
    bool m_player_running = true;
#endif
    long double m_time = 0;

    std::vector<Player> m_players;
    /// Should be protected with m_plat_mutex.
    std::vector<Platform> m_platforms;
    std::vector<Coin> m_coins;

    std::default_random_engine m_random_generator;
    std::uniform_real_distribution<> m_real_distrib;

    GameState &operator=(GameState &&state) {
      m_seed = state.m_seed;
      m_last_update = state.m_last_update;
      m_score = state.m_score;
      m_alive = state.m_alive;
      m_running = state.m_running;
      m_time = state.m_time;
#ifdef _TEST
      m_player_running = state.m_player_running;
#endif
      m_players = std::move(state.m_players);
      m_platforms = std::move(state.m_platforms);
      m_coins = std::move(state.m_coins);
      m_random_generator = state.m_random_generator;
      m_real_distrib = state.m_real_distrib;
      return *this;
    }
  };

  bool m_launched = false;

  Session &m_session;
  GameState m_state;
  GameMenu m_menu;
  MapGenerator m_map_generator;
  TimeManager m_time_manager;

  OptionalRef<sf::RenderWindow &> m_window;
  bool m_close_on_quit = true;
  bool m_input_enabled = true;

  std::vector<OnGameQuitListener> m_game_quit_listeners;
  std::vector<OnGameOverListener> m_game_over_listeners;

  static sf::Font font;

  /**
   * Update the game and its object based on the elapsed time (since last
   * udpate).
   *
   * @param elapsed In seconds.
   * @return false If the player has lost (true otherwise)
   */
  bool update(double elapsed);

  /**
   * Do routine stuff.
   * The routine stuff includes:
   * - updating the game, if a game is running
   * - rendering the game, if a window is attached
   */
  void tick();
  /**
   * This method is responsible to run tick repeatedly until
   * the game is quitted.
   */
  void manager_loop();

  /**
   * Notify the game that a key has been pressed.
   * The event is sent either to the game or the menu, depending
   * on the state of the game.
   */
  void notifyKeyPressed(const sf::Keyboard::Key &);
  /**
   * Notify the game that a key has been released.
   * The event is sent either to the game or the menu, depending
   * on the state of the game.
   */
  void notifyKeyReleased(const sf::Keyboard::Key &);

  /**
   * Notify a SFML event to the game.
   * The way the event is handled depends on the type of the event and
   * the state of the game.
   * Unsupported or unrecognized events are ignored.
   *
   * @see notifyKeyPressed
   * @see notifyKeyReleased
   */
  void notifyEvent(const sf::Event &);

  /// Called when the game quits. Responsible for calling listeners.
  void onGameQuit();
  /// Called when the game stops. Responsible for calling listeners.
  void onGameStop();

  /**
   * Draw the game in the window. Should NOT draw the backround.
   * Calling this method requires that a window should be attached.
   */
  void drawAlive();

  /**
   * Draw the menu in the attached window (when the game is not running).
   * Should NOT draw the backround.
   * Calling this method requires that a window should be attached.
   */
  void drawMenu();

  /**
   * Draw the entire game in the attached window.
   * Calling this method requires that a window should be attached.
   */
  void draw();
  /**
   * Indicates whether new platforms should be generated.
   */
  bool needsNewPlatform() const;

public:
  /**
   * Construct a new Game Manager object
   *
   * @param session The session is the object used to create a save feature.
   * @param seed The seed to initialize the random generator. Leave 0 to use
   * a default value based on the current time.
   * @param num_player The number of players in the game. Must be 1 for now.
   */
  GameManager(Session &session, unsigned int seed = 0,
              unsigned int num_player = 1);
  ~GameManager();

  /**
   * Load the assets (e.g. the font).
   * This static method should be called once and for all at the beginning of
   * the program.
   */
  static void loadAssets();

  /**
   * Screen-independent width of the game.
   */
  static const int TOTAL_HORIZONTAL_DIV = 1800;
  /**
   * Screen-independent height of the game.
   */
  static const int TOTAL_VERTICAL_DIV = 1000;

  static double constexpr PLAYER_WIDTH = TOTAL_HORIZONTAL_DIV / 30.0;
  static double constexpr PLAYER_HEIGHT = TOTAL_VERTICAL_DIV / 10.0;

  /**
   * Unit: vertical div per second^2
   */
  static double constexpr GRAVITY_ACCELERATION = TOTAL_VERTICAL_DIV / 2.0;

  /**
   * Returns the current horizontal speed of the game, in
   * horizontal-div-per-second.
   */
  double getGameSpeed() const;

#ifdef _TEST
  /**
   * Make the player stop running (i.e. force getGameSpeed() to return 0).
   * This operation is irreversible for the game in progress.
   * Used only by tests.
   */
  void stopRunning();
#endif
  /**
   * Get the score of the player. The score should be a function of the time
   * elapsed since the beginning of the game.
   */
  double getScore() const;
  /**
   * Get the time elapsed since the game has started.
   *
   * @note The time is not guaranteed to be the same as the time,
   * although the score is obviously likely to increase over time.
   */
  double getElapsedTime() const;
  /**
   * Get the player by id.
   *
   * @param id The id of the player. Should be 0 for now.
   * @throws If no player is found with this id.
   */
  Player &getPlayer(int id);
  /**
   * Get the session used to save the progress of the user.
   */
  Session &getSession();

  /**
   * @brief Returns true if the player is lying on a platform,
   * false if they are falling or in the air.
   * @param platform If provided, and the player is on a
   * platform, the pointer will be assigned this platform.
   */
  bool isOnAPlatform(const Player &player, Platform *platform) const;
  /**
   * @brief Returns true if the player is colliding any of the platforms.
   *
   * @param platform If provided, and the player is in collision with a
   * platform, the pointer will be assigned the collided platform.
   */
  bool isCollidingPlatform(const Player &player, Platform *platform) const;

  /**
   * Return a pseudo-random double value between min and max.
   */
  double randDouble(double min, double max);

  /**
   * Return the last (typically the right-most) platform.
   * Thread safe.
   */
  const Platform &getLastPlatform();

#ifdef _TEST
  /**
   * Add a platform to the game.
   * @param platform The platform to add
   * @param should_jump Indicate whether the player should jump to reach this
   * platform
   * @param t_0 If the player should jump, indicate the time the player should
   * glide for
   * @param T_p Indicate the time after which the player should land on this
   * platform from the moment they leaves the previous platform.
   */
  void addPlatform(Platform &platform, bool should_jump, double t_0,
                   double T_p);
#else
  /**
   * Add a platform to the game.
   * @param platform The platform to add
   */
  void addPlatform(Platform &platform);
#endif
  void addCoin(Coin &coin);

  /**
   * Launch the game manager. This call BLOCKS until the manager is shut down.
   *
   * To make the game start automatically, call startGame before launching the
   * manager. The game will not be updating until the manager is launched. It
   * may be displayed manually by calling the 'render' method.
   * @throws If the game manager is already launched.
   */
  void launchManager();

  /**
   * Stop the game and shut the manager down. The thread that initially launched
   * the game manager is unblocked. If the game manager is not launched, this
   * method has no effect. The game manager may be launched again after it has
   * been shut down.
   */
  void quitGame() noexcept;
  /**
   * Start the game. If the game has already been started, this method has no
   * effect.
   */
  void startGame() noexcept;
  /**
   * Stop the game. It is then necessary to call resetGame() before
   * starting the game again.
   * If the game is not running, this method only resets the menu.
   */
  void stopGame() noexcept;
  /**
   * Pause the game without stopping it.
   * If the game is already paused, or is not started at all, this method only
   * resets the menu.
   */
  void pauseGame() noexcept;
  /**
   * Resume the game. If the game is not paused, or is not started at all, this
   * method has no effect.
   */
  void resumeGame() noexcept;
  /**
   * Pause the game if it is running, and resume the game if it is paused.
   * If the game is not started, this method does NOT start it (but may reset
   * the menu).
   */
  void pauseOrResumeGame() noexcept;

  /**
   * Resets the game. If the game is running, it is automatically stopped.
   * When this method returns, the game is ready to be started with startGame().
   * It is not necessary to call this method before starting the game for the
   * first time.
   *
   * @param seed The seed to initialize the random generator. Leave 0 to use
   * a default value based on the current time.
   * @param num_player The number of players in the game. Must be 1 for now.
   */
  void resetGame(unsigned int seed = 0, unsigned int num_player = 1);
  /**
   * Indicate whether the player is alive.
   * It is equivalent to asking whether the game is started.
   */
  bool isAlive();

  /**
   * Return the time manager associated to this game manager.
   */
  TimeManager &getTimeManager();
  /**
   * Set the time manager of this game manager.
   * The time manager cannot be changed when a game is started.
   * Note: using a time manager with a high speed does not make the
   * computer compute faster. This will cause the tick pace to increase
   * and lead to inaccuracies in the computations of the moves.
   *
   * @throws If a game is started.
   */
  void setTimeManager(const TimeManager &timeManager);

  /**
   * Register a listener to be invoked when the game is quitted.
   */
  void addGameQuitListener(const OnGameQuitListener &listener);
  /**
   * Register a listener to be invoked when the game is stopped
   * (either because the player has lost or the game is stopped through the
   * menu).
   */
  void addGameOverListener(const OnGameOverListener &listener);
  /**
   * Draw the game in the attached window, if any, and process input events,
   * if input is enabled.
   * If no window is attached, this method has no effect.
   */
  void render();

  /**
   * Attach a window to the game manager.
   * The attached window will be used to display the game and to send
   * input events to the game.
   * If a window is already attached, it is detached and replace with
   * the new one.
   */
  void attachWindow(sf::RenderWindow &window);
  /**
   * Detach the currently attached window. If no window is attached,
   * this method has no effect.
   * Detaching a window does NOT close it.
   */
  void detachWindow();
  /**
   * Indicate whether the game accepts inputs from the attached window.
   * This is true by default.
   */
  bool isInputEnabled() const;
  /// Allow the game to receive future inputs from the attached window.
  void enableInput();
  /**
   * Tell the game not to process future inputs from the attached window,
   * until enableInput is called.
   */
  void disableInput();
  /**
   * Indicate whether the attached window (if any) should be closed
   * when the game is quitted.
   * Defaults to true.
   */
  bool willCloseWindowOnQuit() const;
  /**
   * Set whether the attached window (if any) should be closed
   * when the game is quitted.
   */
  void setCloseWindowOnQuit(bool closeOnQuit);
};

#include "Platform.hpp"
#include "Player.hpp"

#endif
