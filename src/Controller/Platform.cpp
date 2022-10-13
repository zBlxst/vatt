// -*- lsst-c++ -*-

#include "Platform.hpp"
#include "Player.hpp"
#include <cmath>

std::vector<Platform> Platform::allInstances = {};

Platform::Platform(float x, float y, float width, float height) : m_hb(Hitbox(x, y, width, height)) {}
Platform Platform::dummyPlatform() { return Platform(0,0,0,0); }

void Platform::createPlatform(float x, float y, float width, float height){
    allInstances.push_back(Platform(x, y, width, height));
}

bool Platform::moveLeft(float speed) {
    m_hb.move(-speed, 0);

    std::vector<Player> players = Player::getAllInstances();
    if (std::any_of(players.begin(), players.end(), [this](Player p){return p.getHitBox().isColliding(getHitBox());})) {
        return false;
    }
    return true;

}

bool Platform::movePlatforms(float speed) {
    std::vector<Platform> temp;
    bool alive = true;
    for(Platform &p : allInstances) { 
        alive = p.moveLeft(speed) && alive;

        if(p.getRight() >= -Board::TOTAL_HORIZONTAL_DIV){
            temp.push_back(p);
        }
    }    
    allInstances = temp;
    return alive;
}

std::vector<Platform> Platform::getAllInstances() {
    std::vector<Platform> copy_instances(allInstances);       
    return copy_instances;        
}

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
    /**
     * @brief Solves the equation ax^2 + bx + c = 0,
     * provided b^2 - 4ac >= 0.
     * 
     * @return Returns the second real solution: (-b + sqrt(DELTA)) / (2a).
     * If the equation has no real solution, the result is unspecified.
     */
    float solve(float a, float b, float c){   
        float delta = pow(b, 2) - 4 * a * c;
        if(delta >= 0){
            return (-b + sqrt(delta)) / (2 * a);
        }
        return -1;
    }


}

void Platform::generatePlatforms(Board board){

    Platform last_plat = allInstances.back();
    if(last_plat.getX() > 2 * Board::TOTAL_HORIZONTAL_DIV){
        return; //no need to generate
    }
    
    // The following assumes that the acceleration along the X axis is insignificant during the fall.
    // Should this assumption become no longer reasonnable (when increasing difficulty is implemented),
    // the platform generation method should be revised.

    // METHOD:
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

    // PHYSICS:
    // The following relationships hold:
    //          y = (1 / 2) * g * ((dx)^2 / (v_x)^2) + (v_jmp / v_x)dx + y_0
    // (1)      y_min = y_0 - (v_jmp)^2 / (2 * g)
    // (4.1)    v_jmp_min = -sqrt(2 * g * (y_0 - new_y))
    // (If new_y > y_0 then v_jmp_min = 0 (no need to jump))
    // TODO: adapt the method when rolls are implemented
    
    
    const float MAX_Y = Board::TOTAL_VERTICAL_DIV - Platform::PLATFORM_HEIGHT;
    const float MIN_Y = Player::getPlayer(0).getHeight() * 1.5;

    const float v_x = board.getGameSpeed();       
    //0.9 is a arbitrary safety margin 
    const float v_jmp_max = -0.9 * Player::BASE_JUMP_HEIGHT * Board::TOTAL_VERTICAL_DIV;
    // A brief pressure on jump key approximately gives this power:
    //(to be updated if the jump power computation method is changed)
    const float MIN_JMP_POWER = -0.6 * Player::BASE_JUMP_HEIGHT * Board::TOTAL_VERTICAL_DIV;

    const float y_0 = last_plat.getY();
    const float x_0 = last_plat.getRight();


    // 1)
    float min_y = y_0 - pow(v_jmp_max, 2) / (2 * Board::GRAVITY_ACCELERATION);
    if(min_y < MIN_Y){
        min_y = MIN_Y;
    }
    // 2)
    float y = randFloat(min_y, MAX_Y);
   
    // 3)   
    bool can_avoid_jump = y > y_0;
    bool will_need_jump = !can_avoid_jump || randFloat(0, 1) > 0.5;
   
    const float coeff_a = Board::GRAVITY_ACCELERATION / (2 * pow(v_x, 2));
    const float coeff_c = y_0 - y;
  
    // 4)
    float expected_hit_dx;

    if(will_need_jump) {
        float v_jmp_min = can_avoid_jump ? MIN_JMP_POWER : -sqrt(2 * Board::GRAVITY_ACCELERATION * (y_0 - y));
        v_jmp_min = std::min(v_jmp_min, MIN_JMP_POWER);

        float hit_dx_min = PolynomCalc::solve(coeff_a, v_jmp_min / v_x, coeff_c);
        float hit_dx_max = PolynomCalc::solve(coeff_a, v_jmp_max / v_x, coeff_c);

        expected_hit_dx = randFloat(hit_dx_min, hit_dx_max); 
    } else{
        expected_hit_dx = PolynomCalc::solve(coeff_a, 0, coeff_c);
    }

    // 5)
    float left = expected_hit_dx - randFloat(Board::TOTAL_HORIZONTAL_DIV * 0.01, Board::TOTAL_HORIZONTAL_DIV * 0.05);
    float right = expected_hit_dx + randFloat(Board::TOTAL_HORIZONTAL_DIV * 0.1, Board::TOTAL_HORIZONTAL_DIV * 0.3);
    
    Platform::createPlatform(x_0 + left, y, right - left, Platform::PLATFORM_HEIGHT);

    //Continue generation if needed.
    Platform::generatePlatforms(board);


}