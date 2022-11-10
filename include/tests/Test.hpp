// -*- lsst-c++ -*-

#ifndef _TEST_HPP_
#define _TEST_HPP_

#include "GameWindow.hpp"
#include <future>
#include <unistd.h>

#ifndef _TEST
#error                                                                         \
    "Should not compile tests without defining _TEST! Make sure your command is correct."
#endif

template <typename... Args> class Test {

private:
  void testFailed() {
    std::cout << "\033[1;31mTEST FAILED: \033[0m" << m_name << std::endl;
  }
  void testSucceeded() {
    std::cout << "\033[1;32mTEST SUCCEEDED: \033[0m" << m_name << std::endl;
  }

protected:
  virtual bool _runTest(GameWindow &window, GameManager &game,
                        const Args &...arguments) = 0;
  virtual bool onBeforeRun(GameWindow &window, GameManager &game,
                           const Args &...arguments) {
    return true;
  }
  virtual bool allowInput() const { return false; }
  virtual bool autoStartGame() const { return false; }
  virtual bool detachOnDefeat() const { return true; }

  std::string m_name;
  Test(const std::string &name) : m_name(name) {}

public:
  bool runTest(GameWindow &window, const Args &...arguments) {

    if (!allowInput()) {
      window.disableInput();
    }
    window.setAutoStartAttachedGame(autoStartGame());

    GameManager game;
    if (!onBeforeRun(window, game, arguments...)) {
      testFailed();
      return false;
    }

    std::future<bool> result =
        std::async([this, &window, &game, &arguments...]() {
          usleep(100);
          const bool result = this->_runTest(window, game, arguments...);
          window.detachGame();
          return result;
        });

    window.attachGame(game, detachOnDefeat());
    game.quitGame();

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