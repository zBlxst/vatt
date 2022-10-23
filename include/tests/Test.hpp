// -*- lsst-c++ -*-

#ifndef _TEST_HPP_
#define _TEST_HPP_

#include "GameWindow.hpp"

#ifndef _TEST
#error "Should not compile tests without defining _TEST! Make sure your command is correct."
#endif

class Test {

    protected:
    virtual bool _runTest(GameWindow &window) = 0;
    std::string m_name;
    Test(const std::string &name);

    public:
    bool runTest(GameWindow &window);

};

#endif