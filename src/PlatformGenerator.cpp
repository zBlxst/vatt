#include "PlatformGenerator.hpp"
#include "calc/PolynomCalc.hpp"
#include "Board.hpp"
#include "Player.hpp"

const Length PlatformGenerator::PLAYER_MAX_Y = Length(Board::TOTAL_VERTICAL_DIV - Platform::PLATFORM_HEIGHT);
const Length PlatformGenerator::PLAYER_MIN_Y = Length(Board::PLAYER_HEIGHT * 1.5);
const Speed PlatformGenerator::V_JMP = Speed(-Player::BASE_JUMP_SPEED * Board::TOTAL_VERTICAL_DIV);

const Acceleration PlatformGenerator::g = Acceleration(Board::GRAVITY_ACCELERATION);
const Acceleration PlatformGenerator::G_0 = -Player::BASE_GLIDE_POWER * g;
const Time PlatformGenerator::T_max = Time(Player::MAX_GLIDE_DURATION);

const Quantity<1, -3> PlatformGenerator::COEFF_A = -G_0 / (6 * T_max);
const Acceleration PlatformGenerator::COEFF_B = (G_0 + g) / 2;
const Speed PlatformGenerator::COEFF_C = V_JMP;

const Time PlatformGenerator::time_max = std::get<1>(PolynomCalc::solve2<0, 1, 1, -1>(-G_0 / (2 * T_max), G_0 + g, V_JMP));
const Length PlatformGenerator::MAX_Y_VAR = COEFF_A * time_max.cube() + 
                                            COEFF_B * time_max.square() +
                                            COEFF_C * time_max;
template<int L, int T>
Quantity<L, T> PlatformGenerator::randQuantity(Board &board, const Quantity<L, T> &min, const Quantity<L, T> &max) {
    return Quantity<L, T>(board.randDouble(min.requireRealValue(), max.requireRealValue()));
}

Platform PlatformGenerator::nextPlatform(const Platform &last_plat, Board &board){
    
    // The following assumes that the acceleration along the X axis is insignificant during the jump.
    // Should this assumption become no longer reasonnable (when increasing difficulty is implemented),
    // the platform generation method should be revised.
    
    // GENERAL METHOD:
    // 1)-  compute the maximum height (=minimum Y) of a point reachable by jumping
    // 2)-  take a random reachable height for the new platform
    // 3)-  check whether the player needs to jump to reach the new platform
    //      if the platform is reachable with and without jumping, choose whether the player will have to jump
    // 4.1) if the player has to jump: compute the minimum and maximum horizontal distance traveled during a jump
    //      between the previous and the new height, then 
    //      take a random distance between the minimum and maximum distance
    // 4.2) if the player does not have to jump, compute the horizontal distance traveled during a free fall
    //      from the previous platform
    // Steps 1-4 give a point (X, Y) where the player should hit the new platform.
    // 5)-  take some random left and right margins around this point    

    // GAME MECHANICS:
    // The player can jump with a fixed initial speed 'v_jmp' (see Player::BASE_JUMP_SPEED), 
    // then glide in the air for a short time 't_0' <= 'T_max' (see Player::MAX_GLIDE_DURATION).
    // They cannot restart gliding after they have stopped doing so (until they jump again).
    // The player must be on a platform to initiate a jump.    
    // The player cannot (yet) use rolls to increase their speed.

    // Gliding has the effect to reduce gravity (or to add an upward acceleration)
    // The gliding effect is linearly decreasing over time :
    // G(t) = G_0 * (1 - t/T_max) if t <= t_0 <= T_max ; 0 otherwise
    // The player automatically stops gliding when they hit the ground.

    // PHYSICS:

    // def: X  = x - x_0
    // Jump:
    // y(t < t_0)   = -G_0 / (6 * T_max) * t^3 + (G_0 + g) / 2 * t^2 + v_0 * t + y_0
    // y(t)         = (1 / 2) * g * t^2 + v_jmp * t + (G_0 / 2) * (~t)^2 * (1 - ~t / (3 * T_max)) + y_0
    //     where ~t = min(t, t_0)

    // No jump:
    // y(t) = (1 / 2) * g * t^2 + y_0
    //      = (1 / 2) * g * (X / V_X)^2 + y_0

    // TODO: adapt the method when rolls are implemented

    // The function relies on the template class Quantity<L, T> (and Scalar, Length, Time, Speed, Acceleration)
    // to provide compile-time dimensional analysis in order to ensure
    // that all the physical formulas are homogeneous (see include/physics/Quantity.hpp).
    
    const Speed v_x = Speed(board.getGameSpeed());       

    const Length y_0 = Length(last_plat.getY());
    const Length x_0 = Length(last_plat.getRight());

    // 1)
    Length min_y = y_0 + MAX_Y_VAR;

    if(min_y < PLAYER_MIN_Y){
        min_y = PLAYER_MIN_Y;
    }
    // 2)
    Length y = randQuantity(board, min_y, PLAYER_MAX_Y);
   
    // 3)   
    bool can_avoid_jump = y > y_0;
    bool will_need_jump = !can_avoid_jump || board.randDouble(0, 1) > 0.5;
  
    // 4)

    Length expected_hit_dx(0);
    if(will_need_jump) {
        std::vector<Time> hit_dt_bounds = PolynomCalc::solve3<0, 1, 1, 0>(COEFF_A, COEFF_B, COEFF_C, y_0 - y);
        Time expected_hit_dt = randQuantity(board, hit_dt_bounds[1], hit_dt_bounds[2]);
        expected_hit_dx = v_x * expected_hit_dt;
    } else{
        expected_hit_dx = std::get<1>(PolynomCalc::solve2<1, 0, 1, 0>(1 / 2 * g / v_x.square(), Scalar(0), y_0 - y));
    }

    // 5)
    float left = expected_hit_dx.requireRealValue() - board.randDouble(Board::TOTAL_HORIZONTAL_DIV * 0.01, Board::TOTAL_HORIZONTAL_DIV * 0.05);
    float right = expected_hit_dx.requireRealValue() + board.randDouble(Board::TOTAL_HORIZONTAL_DIV * 0.1, Board::TOTAL_HORIZONTAL_DIV * 0.3);
    
    return Platform(x_0.requireRealValue() + left, y.requireRealValue(), right - left, Platform::PLATFORM_HEIGHT);

}
