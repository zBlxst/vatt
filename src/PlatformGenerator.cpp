// -*- lsst-c++ -*-

#include "PlatformGenerator.hpp"
#include "GameManager.hpp"
#include "Player.hpp"
#include <unistd.h>
#include <chrono>
#include <tuple>
#ifdef _DEBUG
#include <iostream>
#endif

const Length PlatformGenerator::PLAYER_MAX_Y = Length(GameManager::TOTAL_VERTICAL_DIV - Platform::PLATFORM_HEIGHT);
const Length PlatformGenerator::PLAYER_MIN_Y = Length(GameManager::PLAYER_HEIGHT * 1.5);
const Speed PlatformGenerator::V_JMP = Speed(-Player::BASE_JUMP_SPEED);

const Acceleration PlatformGenerator::g = Acceleration(GameManager::GRAVITY_ACCELERATION);
const Acceleration PlatformGenerator::G_0 = Acceleration(-Player::BASE_GLIDE_POWER);
const Time PlatformGenerator::T_max = Time(Player::MAX_GLIDE_DURATION);

const Time PlatformGenerator::computeT_1() {
    const Polynomial<2, 0, 1, 1, -1> derivative(-G_0 / (2 * T_max), G_0 + g, V_JMP);
    const Time root = derivative.positiveRoots().front();
    if(root < T_max){
        return root;
    }
    return T_max;
}

const Time PlatformGenerator::T_1 = computeT_1();

const Polynomial<3, 0, 1, 1, 0> PlatformGenerator::Y_BEFORE_GLIDING_ENDS(-G_0 / (6 * T_max), (G_0 + g) / 2, V_JMP, Length(0));

const Polynomial<2, 0, 1, 1, 0>  PlatformGenerator::getYAfterGlidingEnds(const Time &t_0, const Length &y_0){
    return Polynomial<2, 0, 1, 1, 0>(g / 2, V_JMP + G_0 * (t_0 - t_0.square() / (2 * T_max)),
                                        G_0 * (t_0.cube() / (3 * T_max) - t_0.square() / 2) + y_0);
}

const Length PlatformGenerator::getY(const Time &t, const Time &t_0, const Length &y_0){
    if(t < t_0){
        return Y_BEFORE_GLIDING_ENDS.eval(t) + y_0;
    }else{
        return getYAfterGlidingEnds(t_0, y_0).eval(t);
    }
}

const Time PlatformGenerator::getCriticalTime(const Time &t_0) {
    if(t_0 > T_1){
       return getCriticalTime(T_1);
    }
    return -(V_JMP + G_0 * (t_0 - t_0.square() / (2 * T_max))) / g;
}

const Polynomial<4, 0, 1, 1, 0> PlatformGenerator::JUMP_HEIGHT =
    Polynomial<4, 0, 1, 1, 0>(-G_0.square() / (8 * T_max.square() * g),
                                    G_0 * (2 * g + 3 * G_0) / (6 * g * T_max),
                                    G_0 / 2 * ((V_JMP - G_0 * T_max) / (g * T_max) - Scalar(1)),
                                    -G_0 * V_JMP / g,
                                    -V_JMP.square() / (2 * g));

const Length PlatformGenerator::H_MIN = -V_JMP.square() / (2 * g);
const Length PlatformGenerator::H_MAX = JUMP_HEIGHT.eval(T_1);

template<int L, int T>
Quantity<L, T> PlatformGenerator::randQuantity(const Quantity<L, T> &min, const Quantity<L, T> &max) {
    return Quantity<L, T>(m_board.randDouble(min.requireRealValue(), max.requireRealValue()));
}

const Time PlatformGenerator::getFallTime(const Length &y_0,
                                                    const Length &y) {
    return (2 * (y - y_0) / g).sqrt();
}

const Time PlatformGenerator::getMinJumpLandingTime(const Length &y_0,
                                                    const Length &y) {
    if(y > y_0 + H_MIN){
        return getYAfterGlidingEnds(Time(0), y_0 - y).positiveRoots().back();
    }else{
        return getCriticalTime((JUMP_HEIGHT + y_0 - y).positiveRoots().front());
    }
}

const Time PlatformGenerator::getMaxJumpLandingTime(const Length &y_0,
                                                    const Length &y) {
    if(T_max < T_1 || y > getY(T_max, T_max, y_0)) {
        return getYAfterGlidingEnds(T_max, y_0 - y).positiveRoots().back();
    }else{
        return (Y_BEFORE_GLIDING_ENDS + y_0 - y).positiveRoots().back();
    }
}

const Time PlatformGenerator::takeRandomLandingTime(const bool should_jump,
                                                    const Length &y_0,
                                                    const Length &y) {
    if(should_jump) {
        // 3.a)
        Time min_hit_dt = getMinJumpLandingTime(y_0, y);        
        Time max_hit_dt = getMaxJumpLandingTime(y_0, y);   

        return randQuantity(min_hit_dt, max_hit_dt);

    } else{
        // 3.b)
        return (2 * (y - y_0) / g).sqrt();
    }
}

const std::tuple<Time, Length> PlatformGenerator::fixCollisions(const Speed &v_x, const Length &y_0, const Length &y, const Time &T_p, const Time &t_0) {
    const Time epsilon = Time(5e-2);
    
    const Length w = Length(GameManager::PLAYER_WIDTH);
    
    const Time t_c = getCriticalTime(t_0);
    const Time t_x = T_p - w / v_x;
    if(t_x <= t_c && y <= getY(t_x, t_0, y_0)){
        const Time T_p2 = t_c + w / v_x + epsilon;
        const Length y2 = getY(T_p2, t_0, y_0);

        return {T_p2, y2};
    }
    return {T_p, y};

}

const Time PlatformGenerator::getExpectedGlidingTime(const Time &T_p, const Length &y_0, const Length &y) {
    const Polynomial<3, 0, 1, 1, 0> y_hat = Polynomial<3, 0, 1, 1, 0>(G_0 / (3 * T_max), - G_0 / 2 * (T_p / T_max + Scalar(1)),
                                                                            G_0 * T_p, g * T_p.square() / 2 + V_JMP * T_p + y_0 - y);   
    
    std::vector<Time> roots = y_hat.positiveRoots();
    if(roots.size() > 0){
        return roots.front();
    }
    return Time(0);        
}

void PlatformGenerator::generatePlatform(){

    while(m_generating && !m_board.needsNewPlatform()){
        usleep(1000);
    }
    if(!m_generating){
        return;
    }

    // SEE THE PDF FOR EXPLANATION OF THE METHOD AND THE IMPLEMENTATION.

    // ------------------------------------------------

    // TODO: revise the method if the horizontal speed is likely to increase fast.
    // TODO: revise the method when rolls are implemented.
    
    // -------- GENERAL METHOD [COPIED FROM THE PDF]: --------
    // 1)-  take a random reachable height for the new platform (the maximum height of a jump is a constant,
    //      and the height of the previous platform will be known)
    // 2)-  check whether the player needs to jump to reach the new platform
    //      (basically, the player has to jump if the new platform is higher than the previous one);
    //      if the platform is reachable with and without jumping, choose whether the player will have to jump
    //      
    // 3.a) if the player has to jump: compute the time range in which the player will "land" on the platform,
    //      and choose a point in this range.
    // 3.b) if the player does not have to jump, compute the horizontal distance traveled during a free fall
    //      from the previous platform
    // Steps 1 to 3 give a point (X, Y) where the player should hit the new platform.
    // 4)-  take some random left and right margins around this point    

    // ------------------------------------------------
    
    // The function relies on the template class Quantity<L, T> (and Scalar, Length, Time, Speed, Acceleration)
    // to provide compile-time dimensional analysis in order to ensure
    // that all the physical formulas are homogeneous (see include/calc/Quantity.hpp).
    
    Platform &last_plat = m_board.getLastPlatform();
    const Length y_0 = Length(last_plat.getY());

    // 1)
    Length min_y = y_0 + H_MAX;
    if(min_y < PLAYER_MIN_Y){
        min_y = PLAYER_MIN_Y;
    }
    Length y = randQuantity(min_y, PLAYER_MAX_Y);
   
    // 2)   
    bool can_avoid_jump = y > y_0;
    bool will_need_jump = !can_avoid_jump || m_board.randDouble(0, 1) > 0.5;
  
    // 3)
    Time T_p = takeRandomLandingTime(will_need_jump, y_0, y);
    const Time t_0 = getExpectedGlidingTime(T_p, y_0, y);

    const Speed v_x = Speed(m_board.getGameSpeed());
    if(will_need_jump){
        auto fix = fixCollisions(v_x, y_0, y, T_p, t_0);
        T_p = std::get<0>(fix);
        y = std::get<1>(fix);
    }

    Length expected_hit_dx = v_x * T_p;

    // 4)
    double left = expected_hit_dx.requireRealValue();
    double right = expected_hit_dx.requireRealValue() + m_board.randDouble(GameManager::TOTAL_HORIZONTAL_DIV * 0.1, GameManager::TOTAL_HORIZONTAL_DIV * 0.4);
    
    double x_0 = last_plat.getRight() - GameManager::PLAYER_WIDTH;
    if(!will_need_jump){
        x_0 += GameManager::PLAYER_WIDTH;
    }

    const Platform newPlatform(x_0 + left, y.requireRealValue(), right - left, Platform::PLATFORM_HEIGHT);

#ifdef _TEST
    last_plat._test_should_jump = will_need_jump;
    last_plat._test_exp_landing_time = T_p.requireRealValue();
    last_plat._test_exp_gliding_time = t_0.requireRealValue();
#endif

    m_board.addPlatform(newPlatform);

    generatePlatform();

}


void PlatformGenerator::startGeneration() noexcept {
    if(m_generating){
        return;
    }
    m_generating = true;
    m_generator = std::thread(&PlatformGenerator::generatePlatform, this);
}

void PlatformGenerator::stopGeneration() noexcept {
    m_generating = false;
    if(m_generator.joinable()){
        m_generator.join();
    }
}