// -*- lsst-c++ -*-

#ifndef _TEST_HPP_
#define _TEST_HPP_

#include "GameWindow.hpp"

#ifndef _TEST
#error "Should not compile tests without defining _TEST! Make sure your command is correct."
#endif


template<typename... Args>
class Test {

    protected:
    virtual bool _runTest(GameWindow &window, const Args&... arguments) = 0;
    std::string m_name;
    Test(const std::string &name) : m_name(name) {}

    public:
    bool runTest(GameWindow &window, const Args&... arguments){
        if(!_runTest(window, arguments...)){
            std::cout << "\033[1;31mTEST FAILED: \033[0m" << m_name << std::endl;
            return false;
        }else{
            std::cout << "\033[1;32mTEST SUCCEEDED: \033[0m" << m_name << std::endl;
            return true;
        }
    }

};

#endif