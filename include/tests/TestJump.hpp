// -*- lsst-c++ -*-

#ifndef _TEST_JUMP_HPP
#define _TEST_JUMP_HPP

#include "Test.hpp"
#include "GameManager.hpp"
#include <tuple>

class TestJump : public Test<> {

    public:
    TestJump();

    private:
    bool _runTest(GameWindow &window) override;    
    std::tuple<double, double, double> simulateJump(GameManager &game, bool glide);

};

#endif