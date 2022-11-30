// -*- lsst-c++ -*-

#ifndef _TEST_HPP_
#define _TEST_HPP_

#include "GameWindow.hpp"
#include "Session.hpp"
#include <future>
#include <unistd.h>

#ifndef _TEST
#error                                                                         \
    "Should not compile tests without defining _TEST! Make sure your command is correct."
#endif

/**
 * Base class for tests.
 * This class must be inherited.
 *
 * @tparam Args The arguments that the test requires to run,
 * in addition to the game window and the game manager.
 */
template <typename... Args> class Test {

private:
  /**
   * Print a debug message when the test has failed.
   */
  void testFailed() {
    std::cout << "\033[1;31mTEST FAILED: \033[0m" << m_name << std::endl;
  }
  /**
   * Print a debug message when the test is successful.
   */
  void testSucceeded() {
    std::cout << "\033[1;32mTEST SUCCEEDED: \033[0m" << m_name << std::endl;
  }

protected:
  /**
   * Run the test after it has been initialized.
   * In addition to the return value, this method might
   * print debug messages.
   *
   * If detachOnDefeat() returns false or the test completes before the game
   * stops, this method must take care to quit the game before returning.
   *
   * @param window The window in which the game will be displayed during the
   * test
   * @param game  The game manager that will be used for the test
   * @param arguments The additional arguments that will be used by the test.
   * @return true
   * @return false
   */
  virtual bool _runTest(GameWindow &window, GameManager &game,
                        const Args &...arguments) = 0;
  /**
   * Initialize the test before it is run.
   * Subclasses may override this method.
   *
   * @param window The window in which the game will be displayed during the
   * test
   * @param game The game manager that will be used for the test
   * @param arguments The additional arguments that will be used by the test.
   * @return true if the test is ready to be run, false to cancel the
   * execution of the test.
   */
  virtual bool onBeforeRun(GameWindow &window, GameManager &game,
                           const Args &...arguments) {
    return true;
  }
  /**
   * Indicate whether the window should accept user input during the test.
   * The default implementation returns false.
   * This method may be overriden to change this behaviour.
   */
  virtual bool allowInput() const { return false; }
  /**
   * Indicate whether the game should be started before _runTest is called.
   * The default implementation returns false.
   * This method may be overriden to change this behaviour.
   */
  virtual bool autoStartGame() const { return false; }
  /**
   * Indicate whether the game manager should quit when the game
   * stops. The default implementation returns true. This method may be
   * overriden to change this behaviour.
   */
  virtual bool quitOnDefeat() const { return true; }

  /// The user-friendly name of the test. Used only to print debug messages.
  std::string m_name;
  Test(const std::string &name) : m_name(name) {}

public:
  /**
   * @brief Run the test in the given window, with the given arguments (if any).
   *
   * @return true if the test is successful, false otherwise.
   */
  bool runTest(GameWindow &window, const Args &...arguments) {

    Session session = Session::temp();
    GameManager game(session);

    if (!allowInput()) {
      game.disableInput();
    }
    if (autoStartGame()) {
      game.startGame();
    }
    if (quitOnDefeat()) {
      game.addGameOverListener(
          [game](GameManager &manager) { game.quitGame(); });
    }

    if (!onBeforeRun(window, game, arguments...)) {
      testFailed();
      return false;
    }

    game.attachWindow(window);

    std::future<bool> result =
        std::async([this, &window, &game, &arguments...]() {
          usleep(100);
          const bool result = this->_runTest(window, game, arguments...);
          game.detachWindow();
          return result;
        });

    game.launchManager();

    if (!result.get()) {
      testFailed();
      return false;
    } else {
      testSucceeded();
      return true;
    }
  }
};

#endif