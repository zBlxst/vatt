#ifndef _PLATFORM_GENERATOR_HPP_
#define _PLATFORM_GENERATOR_HPP_

#include "calc/Quantity.hpp"
#include "calc/PolynomCalc.hpp"
#include "Platform.hpp"
#include <thread>

class PlatformGenerator {
    
    //See PlatformGenerator.cpp for explanation.
    private:    
    static const Length PLAYER_MAX_Y;
    static const Length PLAYER_MIN_Y;
    static const Speed V_JMP;

    static const Acceleration g;
    static const Acceleration G_0;
    static const Time T_max;
    static const Time T_1;
        
    static const Polynomial<3, 0, 1, 1, 0> Y_BEFORE_GLIDING_ENDS;
    static const Polynomial<2, 0, 1, 1, 0> PARTIAL_Y_AFTER_GLIDING_ENDS;
    static const Polynomial<2, 0, 1, 1, 0> getYAfterGlidingEnds(const Time &t_0, const Length &y_0);
    static const Length getY(const Time &t, const Time &t_0, const Length &y_0);

    static const Length H_MIN;
    static const Length getMaxYVar();
    static const Length H_MAX;

    Board &m_board;
    std::thread m_generator;
    Platform m_last_platform = Platform::dummyPlatform();
    bool m_generating = false;

    template<int L, int T>
    Quantity<L, T> randQuantity(const Quantity<L, T> &min, const Quantity<L, T> &max);    
    void generatePlatform();    
    
    public:
    PlatformGenerator(Board &board) : m_board(board) {};
    void startGeneration();
    void stopGeneration();

};

#endif