// -*- lsst-c++ -*-

#include "Platform.hpp"
#include "Player.hpp"
#include <cmath>
#include <iostream>

sf::Texture Platform::platform_texture;

void Platform::loadAssets(){
    //https://www.flaticon.com/free-icons/wall Wall icons created by Smashicons - Flaticon<
    Platform::platform_texture.loadFromFile("assets/brickwall.jpg");
    Platform::platform_texture.setRepeated(true);
}

Platform::Platform(float x, float y, float width, float height) : RectangleEntity(x, y, width, height) {
    m_sprite.setTexture(Platform::platform_texture);
}
Platform Platform::dummyPlatform() { return Platform(0,0,0,0); }

float randFloat(float min, float max, int precision=3) {
    if(precision < 0){
        throw "Precision cannot be negative";
    }
    if(min == max){
        return min;
    }
    if(min > max){
        return randFloat(max, min);
    }

    long mult = pow(10, precision);    
    long modulo = (int)(mult * (max - min));

    long rnd = rand() * ((long)RAND_MAX + 1) + rand();

    return min + (rnd % modulo) / (float)mult;
}

namespace PolynomCalc {

    float approach3_newton(float a, float b, float c, float d, float min, float max, float eps=1e-4, int max_iter=100){
     
        float root = (min + max) / 2;
        float val = 0, grad = 0;
        int steps = 0;
        do {
            float square = pow(root, 2);
            val = a * pow(root, 3) + b * square + c * root + d;
            grad = 3 * a * square + 2 * b * root + c;

            root -= val / grad;
            if(root > max){
                root = max;
            }
            if(root < min){
                root = min;
            }

        } while((++steps < max_iter || max_iter <= 0) && abs(val) > eps);
    std::cout << "root" << root << "\n";
    std::cout << "val" << val << "\n";
        return root;

    }

      /**
     * @brief Solves the equation ax^2 + bx + c = 0,
     * provided b^2 - 4ac >= 0.
     * 
     * @return Returns the second real solution: (-b + sqrt(DELTA)) / (2a).
     * If the equation has no real solution, the result is unspecified.
     */
    float solve2(float a, float b, float c){   
        float delta = pow(b, 2) - 4 * a * c;
        if(delta >= 0){
            return (-b + sqrt(delta)) / (2 * a);
        }
        return -1;
    }


}

Platform Platform::nextPlatform(Platform &last_plat, Board &board){
    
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

    // The player automatically stops gliding when they hit the ground,
    // so let's always assume: t >= t_0

    // PHYSICS:
    // X            = x - x_0
    // y(t >= t_0)  = (1 / 2) * g * (X / (v_x))^2 + (v_jmp / v_x) * X 
    //                + (G_0 * t_0^2 / 2) * (1 - t_0 / (3 * T_max)) + y_0   

    // y_min(t_0) = y_0 - (v_jmp)^2 / (2 * g) + (G_0 * t_0^2 / 2) * (1 - t_0 / (3 * T_max)) 

    // (4.1)    
    // (If new_y > y_0 then v_jmp_min = 0 (no need to jump))
    // TODO: adapt the method when rolls are implemented
    
    
    const float MAX_Y = Board::TOTAL_VERTICAL_DIV - Platform::PLATFORM_HEIGHT;
    const float MIN_Y = board.getPlayer(0).getHeight() * 1.5;
    const float V_JMP = Player::BASE_JUMP_SPEED * Board::TOTAL_VERTICAL_DIV;
    const float G_0 = -Player::BASE_GLIDE_POWER * Board::GRAVITY_ACCELERATION;
    const float T_max = Player::MAX_GLIDE_DURATION;

    const float v_x = board.getGameSpeed();       

    const float y_0 = last_plat.getY();
    const float x_0 = last_plat.getRight();

    const auto getGlidingTerm = [G_0, T_max](float t_0) { 
        return (float) (G_0  * pow(t_0, 2) / 2 * (1 - t_0 / (3 * T_max)));
    };
    const float MAX_GLIDING_TERM = G_0 * pow(T_max, 2) / 3;


    // 1)
    float min_y = y_0 - pow(V_JMP, 2) / (2 * Board::GRAVITY_ACCELERATION) + MAX_GLIDING_TERM;
    if(min_y < MIN_Y){
        min_y = MIN_Y;
    }
    // 2)
    float y = randFloat(min_y, MAX_Y);
   
    // 3)   
    bool can_avoid_jump = y > y_0;
    bool will_need_jump = !can_avoid_jump || randFloat(0, 1) > 0.5;
   
    const float coeff_a = Board::GRAVITY_ACCELERATION / (2 * pow(v_x, 2));
    const float coeff_b = V_JMP / v_x;
  
    // 4)
    float expected_hit_dx;

    if(will_need_jump) {

        float min_gliding_time = PolynomCalc::approach3_newton(-G_0 / (6 * T_max), 
                                                                G_0 / 2, 
                                                                0,
                                                                y_0 - pow(V_JMP, 2) / (2 * Board::GRAVITY_ACCELERATION),
                                                                
                                                                0,
                                                                Player::MAX_GLIDE_DURATION);
 
        float hit_dx_min = PolynomCalc::solve2(coeff_a, coeff_b, y_0 - y + getGlidingTerm(min_gliding_time));
        float hit_dx_max = PolynomCalc::solve2(coeff_a, coeff_b, y_0 - y + MAX_GLIDING_TERM);

        expected_hit_dx = randFloat(hit_dx_min, hit_dx_max);
    } else{
        expected_hit_dx = PolynomCalc::solve2(coeff_a, 0, y_0 - y);
    }

    // 5)
    float left = expected_hit_dx - randFloat(Board::TOTAL_HORIZONTAL_DIV * 0.01, Board::TOTAL_HORIZONTAL_DIV * 0.05);
    float right = expected_hit_dx + randFloat(Board::TOTAL_HORIZONTAL_DIV * 0.1, Board::TOTAL_HORIZONTAL_DIV * 0.3);
    
    return Platform(x_0 + left, y, right - left, Platform::PLATFORM_HEIGHT);

}

sf::Sprite Platform::getScaledSprite(sf::FloatRect scaled_rect){
    sf::Sprite sprite = m_sprite;
    sprite.setPosition(scaled_rect.left, scaled_rect.top);
    sprite.setTextureRect({0, 0, (int)scaled_rect.width, (int)scaled_rect.height});
    return sprite;
}