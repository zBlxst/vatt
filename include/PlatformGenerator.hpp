#ifndef _PLATFORM_GENERATOR_HPP_
#define _PLATFORM_GENERATOR_HPP_

#include "calc/Quantity.hpp"
#include "Platform.hpp"


class PlatformGenerator {
    
    //See PlatformGenerator.cpp for explanation.
    private:    
    static const Length PLAYER_MAX_Y;
    static const Length PLAYER_MIN_Y;
    static const Speed V_JMP;

    static const Acceleration g;
    static const Acceleration G_0;
    static const Time T_max;

    static const Quantity<1, -3> COEFF_A ;
    static const Acceleration COEFF_B;
    static const Speed COEFF_C;

    static const Time time_max;
    static const Length MAX_Y_VAR;

    template<int L, int T>
    Quantity<L, T> randQuantity(Board &board, const Quantity<L, T> &min, const Quantity<L, T> &max);

    public:
    Platform nextPlatform(const Platform &last_platform, Board &board);


};

#endif