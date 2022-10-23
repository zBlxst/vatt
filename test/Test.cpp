// -*- lsst-c++ -*-

#include "tests/Test.hpp"
#include <iostream>

Test::Test(const std::string &name) : m_name(name) {}

bool Test::runTest(GameWindow &window){
    if(!_runTest(window)){
        std::cout << "\033[1;31mTEST FAILED: \033[0m" << m_name << std::endl;
        return false;
    }else{
        std::cout << "\033[1;32mTEST SUCCEEDED: \033[0m" << m_name << std::endl;
        return true;
    }
}