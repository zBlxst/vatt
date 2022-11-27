// -*- lsst-c++ -*-

#ifndef _TEST_JUMP_HPP
#define _TEST_JUMP_HPP

#include "GameManager.hpp"
#include "Test.hpp"
#include <tuple>

/**
 * Test to check that the actual jump trajectory of the player
 * is consistent with the trajectory predicted by the physical model.
 *
 * This test simulates two jumps and compares the result with the predicted
 * results:
 * - a jump when the player does not glide
 * - a jump when the player glides as long as possible (i.e. for T_max)
 *
 * @see platform_generation.pdf
 */
class TestJump : public Test<> {

public:
  TestJump();

protected:
  bool _runTest(GameWindow &window, GameManager &game) override;
  bool onBeforeRun(GameWindow &window, GameManager &game) override;

private:
  /**
   * Simulate a jump.
   *
   * @param game The game manager
   * @param glide true to make the player glide for T_max,
   * false not to make the player glide at all.
   * @return (actual_jumpDuration, actual_jumpHeight, actual_criticalTime)
   */
  std::tuple<double, double, double> simulateJump(GameManager &game,
                                                  bool glide);
};

#endif