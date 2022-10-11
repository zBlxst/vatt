// -*- lsst-c++ -*-

#include "Player.hpp"
#include "Board.hpp"
#include <math.h> 

std::vector<Player> Player::allInstances = {};

Player::Player(float x, float y, float width, float height) : m_speed_y(0), m_hb(Hitbox(x, y, width, height)) { }

void Player::createPlayer(float x, float y, float width, float height) {
    Player player = Player(x, y, width, height);
    player.m_player_id = allInstances.size();
    allInstances.push_back(player);
}

/**
 * @brief Returns true if the player is lying on a platform,
 * false if they are falling or in the air.
*/
bool Player::isOnAPlatform(){
    for(Platform platform : Platform::getAllInstances()) {
        if(platform.getX() <= getRight()
         && platform.getRight() >= getX()
         && platform.getY() == getBottom() + 1){
            return true;
        }
    }
    return false;
}

bool Player::isCollidingPlatform(Platform *platform){
    for(Platform p : Platform::getAllInstances()) { 
        if(p.getHitBox().isColliding(m_hb)){
            if(platform != NULL){
                *platform = p;
            }
            return true;
        }
    }
    return false;
}

void Player::jump(double power){   
    if(power <= 0){
        return;
    } 
    if(power > 1){
        power = 1;
    }
    power = pow(power, 0.4);
    if(isOnAPlatform()){
        m_speed_y = -power * BASE_JUMP_HEIGHT * Board::TOTAL_VERTICAL_DIV;
    }
    //Cannot jump if the player is not on the ground.
}

/**
 * @brief Tries to move the player vertically to new_y, unless a platform hinders the move.
 * 
 * @param new_y The vertical coordinate the player must move to.
 * Should be computed with m_speed_y
 */
void Player::fall(float new_y){
    if(isOnAPlatform() && new_y > getY()){
        m_speed_y = 0;
        return;
    }
    Platform platform = Platform::dummyPlatform();  
    Player test(getX(), new_y, getWidth(), getHeight());

    if(test.isCollidingPlatform(&platform)){
        if (platform.getBottom() <= getY()){
            //Below the platform, cannot go through it.
            new_y = platform.getBottom() + 1;
        }else if(platform.getY() >= getY()) {
            //The player is on a platform again
            new_y = platform.getY() - getHeight() - 1;
        }
        m_speed_y = 0;
    }

    m_hb.setY(new_y);

}

bool Player::tick(double elapsed){
    m_speed_y += Board::GRAVITY_ACCELERATION * elapsed;
    fall(getY() + m_speed_y * elapsed); 
    return getY() <= Board::TOTAL_VERTICAL_DIV;
}

bool Player::updatePlayers(double elapsed){
    bool alive = true;
    for(Player &player : allInstances){
        alive = player.tick(elapsed) && alive;
    }
    return alive;
}

std::vector<Player> Player::getAllInstances() {
    std::vector<Player> copy_instances(allInstances);       
    return copy_instances;        
}