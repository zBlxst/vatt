// -*- lsst-c++ -*-

#ifndef _TEST_PLAT_GEN_HPP
#define _TEST_PLAT_GEN_HPP

#include "GameManager.hpp"
#include "Test.hpp"

/**
 * A test to check that the platform are generated properly,
 * and the physical model is consistent with the actual results.
 *
 * This test makes play an AI until it loses or the time limit is reached
 * (-1 means no time limit).
 * The test succeeds if the AI does not lose.
 * If no time limit is set, the test cannot succeed and must be stopped
 * manually (with Ctrl + C).
 *
 * @see platform_generation.pdf
 */
class TestPlatformGeneration : public Test<int> {

public:
  TestPlatformGeneration();

protected:
  bool _runTest(GameManager &game, const int &time_limit) override;
};

#endif