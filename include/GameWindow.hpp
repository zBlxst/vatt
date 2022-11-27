// -*- lsst-c++ -*-

#ifndef _GAME_WINDOW_HPP_
#define _GAME_WINDOW_HPP_

#include "GameManager.hpp"
#include <SFML/Graphics.hpp>
#include <functional>
#include <vector>

/**
 * A utility RenderWindow to display the game automatically.
 */
class GameWindow : public sf::RenderWindow {

private:
  bool m_input_enabled = true;
  bool m_game_attached = false;
  bool m_auto_start_game = false;
  /**
   * Called when a game is attached.
   */
  void onGameAttached(GameManager &game);

public:
  GameWindow();
  /// Indicate whether user (keyboard) input is enabled.
  bool isInputEnabled() const;
  void enableInput();
  void disableInput();
  /**
   * Attach the game to this window. If another game is already attached, an
   * exception is thrown. Thereafter, the game will be automatically and
   * continuously drawn in this window until it is detached. This method BLOCKS
   * until the game is detached.
   *
   *  The game is detached when:
   * - detachGame is called explicitly,
   * - the attached game is quitted with GameManager::quitGame, or
   * - the parameter detachOnDefeat is true and the player loses the game
   * (or a new game is started through the game menu).
   *
   * @throw std::logic_error - When another game is already attached.
   */
  void attachGame(GameManager &game, bool detachOnDefeat = false);
  /**
   * Detach the game and releases the thread that called attachGame.
   * If no game was attached, this method has no effect.
   *
   * Detaching the game does NOT stop nor quit it.
   */
  void detachGame();

  /**
   * Set whether the game should be started immediately when it is attached.
   */
  void setAutoStartAttachedGame(bool autoStart);
  /**
   * Indicate whether the game should be started immediately when it is
   * attached.
   */
  bool getAutoStartAttachedGame() const;
};

#endif