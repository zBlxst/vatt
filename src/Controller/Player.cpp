// -*- lsst-c++ -*-

#include "Player.hpp"
#include "Board.hpp"

std::vector<Player*> Player::allInstances = {};

Player::Player(int x, int y, int width, int height) : m_x(x), m_y(y), m_width(width), m_height(height), m_speed_y(0), m_hb(Hitbox(m_x, m_y, m_width, m_height)) {
    allInstances.push_back(this);
}

/**
 * @brief Returns true if the player is lying on a platform,
 * false if they are falling or in the air.
*/
bool Player::isOnAPlatform(){
    for(Platform *platform : Platform::getAllInstances()) {
        if(platform->getX() <= m_x + m_width
         && platform->getX() + platform->getWidth() >= m_x
         && platform->getY() == (int)m_y + m_height + 1){
            return true;
        }
    }
    return false;
}


bool Player::isCollidingPlatform(Platform *platform){
    for(Platform *p : Platform::getAllInstances()) { 
        if(p->getHitBox().isColliding(m_hb)){
            if(platform != NULL){
                *platform = *p;
            }
            return true;
        }
    }
    return false;
}

void Player::jump(double power){   
    if(power < 0){
        return;
    } 
    if(power > 1){
        power = 1;
    }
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
    if(isOnAPlatform() && new_y > m_y){
        return;
    }
    Platform platform;  
    Player test(m_x, new_y, m_width, m_height);
    allInstances.pop_back();

    if(test.isCollidingPlatform(&platform)){
        if (platform.getY() + platform.getHeight() <= m_y){
            //Below the platform, cannot go through it.
            new_y = platform.getY() + platform.getHeight() + 1;
        }else if(platform.getY() >= m_y) {
            //The player is on a platform again
            new_y = platform.getY() - m_height - 1;
        }
        m_speed_y = 0;
    }

    m_y = new_y;
    m_hb.setY(m_y);

}

void Player::tick(double elapsed, float pixelPerVerticalDiv){
    //m_speed_y is screen-independent
    m_speed_y += 5 * elapsed;

    fall(m_y + m_speed_y * elapsed * pixelPerVerticalDiv); 

}