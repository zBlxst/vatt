// -*- lsst-c++ -*-

#ifndef _TEST_PLAT_GEN_HPP
#define _TEST_PLAT_GEN_HPP

#include "GameManager.hpp"
#include "Test.hpp"

/**
 * A test to check that the platform are generated properly,
 * and the physical model is consistent with the actual results.
 *
 * This test makes play an AI until it loses or the score limit is reached
 * (-1 means no score limit).
 * The test succeeds if the AI does not lose.
 * If no score limit is set, the test cannot succeed and must be stopped
 * manually (with Ctrl + C).
 *
 * @see platform_generation.pdf
 */
class TestPlatformGeneration : public Test<int> {

public:
  TestPlatformGeneration();

protected:
  bool _runTest(GameWindow &window, GameManager &game,
                const int &score_limit) override;
};

#endif