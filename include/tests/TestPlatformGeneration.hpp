// -*- lsst-c++ -*-

#ifndef _TEST_PLAT_GEN_HPP
#define _TEST_PLAT_GEN_HPP

#include "GameManager.hpp"
#include "Test.hpp"

class TestPlatformGeneration : public Test<int> {

public:
  TestPlatformGeneration();

protected:
  bool _runTest(GameWindow &window, GameManager &game,
                const int &score_limit) override;
};

#endif