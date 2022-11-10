// -*- lsst-c++ -*-

#ifndef _TEST_JUMP_HPP
#define _TEST_JUMP_HPP

#include "GameManager.hpp"
#include "Test.hpp"
#include <tuple>

class TestJump : public Test<> {

public:
  TestJump();

protected:
  bool _runTest(GameWindow &window, GameManager &game) override;
  bool onBeforeRun(GameWindow &window, GameManager &game) override;

private:
  std::tuple<double, double, double> simulateJump(GameManager &game,
                                                  bool glide);
};

#endif