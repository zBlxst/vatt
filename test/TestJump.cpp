// -*- lsst-c++ -*-

#include "tests/TestJump.hpp"
#include "Player.hpp"
#include "TimeManager.hpp"
#include <iostream>
#include <unistd.h>

TestJump::TestJump() : Test("Jump") {}

std::tuple<double, double, double> TestJump::simulateJump(GameManager &game, bool glide){
    Player &player = game.getPlayer(0);
    const double initialPos = player.getY();
    double h = initialPos;

    TimePoint jumpStart = game.getTimeManager().getCurrentTime();
    TimePoint maxReached = jumpStart;

    player.startJump(game);
    if(!glide){
        player.stopJump(game);
    }
    while(game.isOnAPlatform(player, NULL));
    while(!game.isOnAPlatform(player, NULL)){
        double y = player.getY();
        if(y < h){
            h = y;
            maxReached = game.getTimeManager().getCurrentTime();
        }
    }

    double maxReachTime = maxReached - jumpStart;
    double jumpDuration = game.getTimeManager().getCurrentTime() - jumpStart;

    return {jumpDuration, h - initialPos, maxReachTime};

}

bool TestJump::_runTest(GameWindow &window){
    GameManager game;
    window.attachGame(&game);

    game.stopRunning();
    game.startGame();

    const double EXP_H_MIN = PlatformGenerator::H_MIN.requireRealValue();
    const double EXP_H_MAX = PlatformGenerator::H_MAX.requireRealValue();

    const double T_1 = PlatformGenerator::getCriticalTime(Time(0)).requireRealValue();
    const double T_2 = PlatformGenerator::getCriticalTime(PlatformGenerator::T_1).requireRealValue();

    const double SMALL_DURATION = PlatformGenerator::getMinJumpLandingTime(Length(0), Length(0)).requireRealValue();
    const double LONG_DURATION = PlatformGenerator::getMaxJumpLandingTime(Length(0), Length(0)).requireRealValue();

    //Small jump (no gliding)
    auto [ smallDuration, h_min, s_t_1 ] = simulateJump(game, false);
    
    std::cout << "Small jump lasted: " << smallDuration
                << " (expected: " << SMALL_DURATION << ")" << std::endl;
    std::cout << "H_min = " << h_min << " (expected: " << EXP_H_MIN << ")" << std::endl;
    std::cout << "Maximum reached in " << s_t_1
                     << " (expected: " << T_1 << ")" << std::endl;

    //High jump (t_0 = T_max)
    auto [ longDuration, h_max, s_t_2 ] = simulateJump(game, true);

    std::cout << "High jump lasted: " << longDuration
                << " (expected: " << LONG_DURATION << ")" << std::endl;
    std::cout << "H_max = " << h_max << " (expected: " << EXP_H_MAX << ")" << std::endl;
    std::cout << "Maximum reached in " << s_t_2
                     << " (expected: " << T_2 << ")" << std::endl;
    
    Player &player = game.getPlayer(0);
    player.startJump(game);
    usleep(10000);
    game.stopGame();
    window.detachGame();
    return  std::abs(smallDuration - SMALL_DURATION) < 0.1 && 
            std::abs(h_min - EXP_H_MIN) < 1 &&
            std::abs(s_t_1 - T_1) < 0.1 &&

            std::abs(longDuration - LONG_DURATION) < 0.1 && 
            std::abs(h_max - EXP_H_MAX) < 1 &&
            std::abs(s_t_2 - T_2) < 0.1;
}