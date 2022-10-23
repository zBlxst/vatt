// -*- lsst-c++ -*-

#ifndef _TEST_PLAT_GEN_HPP
#define _TEST_PLAT_GEN_HPP

#include "Test.hpp"
#include "GameManager.hpp"

class TestPlatformGeneration : public Test {

    public:
    TestPlatformGeneration();

    private:
    bool _runTest(GameWindow &window) override;

};

#endif