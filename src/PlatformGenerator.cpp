#include "PlatformGenerator.hpp"
#include "Board.hpp"
#include "Player.hpp"
#include <unistd.h>
#include <chrono>
#ifdef _DEBUG
#include <iostream>
#endif

const Length PlatformGenerator::PLAYER_MAX_Y = Length(Board::TOTAL_VERTICAL_DIV - Platform::PLATFORM_HEIGHT);
const Length PlatformGenerator::PLAYER_MIN_Y = Length(Board::PLAYER_HEIGHT * 1.5);
const Speed PlatformGenerator::V_JMP = Speed(-Player::BASE_JUMP_SPEED);

const Acceleration PlatformGenerator::g = Acceleration(Board::GRAVITY_ACCELERATION);
const Acceleration PlatformGenerator::G_0 = Acceleration(-Player::BASE_GLIDE_POWER);
const Time PlatformGenerator::T_max = Time(Player::MAX_GLIDE_DURATION);
const Time PlatformGenerator::T_1 = -V_JMP / g;

const Polynomial<3, 0, 1, 1, 0> PlatformGenerator::Y_BEFORE_GLIDING_ENDS(-G_0 / (6 * T_max), (G_0 + g) / 2, V_JMP, Length(0));
const Polynomial<2, 0, 1, 1, 0> PlatformGenerator::PARTIAL_Y_AFTER_GLIDING_ENDS(g / 2, V_JMP, Length(0));

const Polynomial<2, 0, 1, 1, 0>  PlatformGenerator::getYAfterGlidingEnds(const Time &t_0, const Length &y_0){
    return PARTIAL_Y_AFTER_GLIDING_ENDS + G_0 / 2 * (t_0.square() - t_0.cube() / (3 * T_max)) + y_0;
}

const Length PlatformGenerator::getY(const Time &t, const Time &t_0, const Length &y_0){
    if(t < t_0){
        return Y_BEFORE_GLIDING_ENDS.eval(t) + y_0;
    }else{
        return getYAfterGlidingEnds(t_0, y_0).eval(t);
    }
}

const Length PlatformGenerator::H_MIN = -V_JMP.square() / (2 * g);

const Length PlatformGenerator::getMaxYVar() {    
    if(T_1 >= T_max){
        return H_MIN + G_0 * T_max.square() / 3;
    }else{
        Time t_c = Y_BEFORE_GLIDING_ENDS.derivative().positiveRoots().back();
        if(t_c <= T_max){
            return Y_BEFORE_GLIDING_ENDS.eval(t_c);
        }else{
            return Y_BEFORE_GLIDING_ENDS.eval(T_max);
        }
    }
}
const Length PlatformGenerator::H_MAX = getMaxYVar();

template<int L, int T>
Quantity<L, T> PlatformGenerator::randQuantity(const Quantity<L, T> &min, const Quantity<L, T> &max) {
    return Quantity<L, T>(m_board.randDouble(min.requireRealValue(), max.requireRealValue()));
}

void PlatformGenerator::startGeneration(){
    if(m_generating){
        return;
    }
    m_generating = true;
    m_generator = std::thread(&PlatformGenerator::generatePlatform, this);
}

void  PlatformGenerator::stopGeneration() {
    m_generating = false;
    m_generator.join();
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
    
    const Platform &last_plat = m_board.getLastPlatform();

    const Speed v_x = Speed(m_board.getGameSpeed());   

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

    Time T_p(0);
    if(will_need_jump) {
        // 3.a)

        Time min_hit_dt(0);

        Polynomial<3, 0, 1, 1, 0> beforeGlidingEnds = Y_BEFORE_GLIDING_ENDS + y_0 - y;
        std::vector<Time> roots;

        if(y > y_0 + H_MIN){
            min_hit_dt = getYAfterGlidingEnds(Time(0), y_0 - y).positiveRoots().back();
        }else if(T_max <= T_1 || y >= getY(T_1, T_1, y_0)){
            min_hit_dt = T_1;
        }else{
            if(roots.size() == 0){
                roots = beforeGlidingEnds.positiveRoots();
            }
            min_hit_dt = roots.front();
        }

        Time max_hit_dt(0);
        if(y > getY(T_max, T_max, y_0)){
            max_hit_dt = getYAfterGlidingEnds(T_max, y_0 - y).positiveRoots().back();
        }else{
            if(roots.size() == 0){
                roots = beforeGlidingEnds.positiveRoots();
            }
            max_hit_dt = roots.back();
        }
        
        T_p = randQuantity(min_hit_dt, max_hit_dt);
    } else{
        // 3.b)
        T_p = (2 * (y - y_0) / g).sqrt();
    }

    Length expected_hit_dx = v_x * T_p;

    // 4)
    double left = expected_hit_dx.requireRealValue();
    double right = expected_hit_dx.requireRealValue() + m_board.randDouble(Board::TOTAL_HORIZONTAL_DIV * 0.1, Board::TOTAL_HORIZONTAL_DIV * 0.4);
    
    const Length x_0 = Length(last_plat.getRight() - Board::PLAYER_WIDTH);

    const Platform newPlatform(x_0.requireRealValue() + left, y.requireRealValue(), right - left, Platform::PLATFORM_HEIGHT);
   
#ifdef _DEBUG
    std::cout << "new platform" << newPlatform << std::endl;
#endif


    m_board.addPlatform(newPlatform);

    generatePlatform();

}
