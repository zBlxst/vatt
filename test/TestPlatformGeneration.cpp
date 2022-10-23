// -*- lsst-c++ -*-

#include "tests/TestPlatformGeneration.hpp"
#include "Player.hpp"
#include "TimeManager.hpp"
#include <iostream>

TestPlatformGeneration::TestPlatformGeneration() : Test("PlatformGeneration") {}

bool TestPlatformGeneration::_runTest(GameWindow &window){
    GameManager game;
  //  game.setTimeManager(TimeManager(10.0));

    Player &player = game.getPlayer(0);
    Platform platform = Platform::dummyPlatform();

    bool was_on_a_platform = true;
    bool gliding = false;

    TimePoint jump_start = game.getTimeManager().getCurrentTime();
    TimePoint leave_platform_time = game.getTimeManager().getCurrentTime();
    double expected_landing_time;    
    game.startGame();

    while(game.isAlive()){
        
        if(game.isOnAPlatform(player, &platform)){
            if(!was_on_a_platform){
                const double landingTime = game.getTimeManager().getCurrentTime() - leave_platform_time;
                if(std::abs(landingTime - expected_landing_time) > 0.1){
                    std::cout << "Landing on the platform in T_p="
                     << landingTime
                     << "s (should have been " << expected_landing_time << "s)" << std::endl;
                }
                const double x_p = player.getX() - platform.getX();
                if(std::abs(x_p) > 5){
                    std::cout << "Landing on the platform at: X=" << x_p
                    << " (should have been around 0)" << std::endl;
                }
            }
            was_on_a_platform = true;
            if(platform._test_should_jump && platform.getRight() <= player.getRight()){
                jump_start = game.getTimeManager().getCurrentTime();
                player.startJump(game);
                gliding = true;
            }
        }else{
            if(was_on_a_platform){
                leave_platform_time = game.getTimeManager().getCurrentTime();
                expected_landing_time = platform._test_exp_landing_time;
            }
            was_on_a_platform = false;
            if(platform._test_should_jump && game.getTimeManager().getCurrentTime() - jump_start >= platform._test_exp_gliding_time){
                player.stopJump(game);
                if(gliding){
                    double glide_dur = game.getTimeManager().getCurrentTime() - jump_start;
                    if(std::abs(glide_dur - platform._test_exp_gliding_time) > 0.05){
                        std::cout << "Stopped gliding after " << glide_dur <<
                            "s (expected: " << platform._test_exp_gliding_time << "s)" << std::endl;
                    }
                }
                gliding = false;
            }
        }

        game.draw(window);
        window.display();
    }
    game.stopGame();
    return false;
}