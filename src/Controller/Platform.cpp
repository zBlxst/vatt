#include "Platform.hpp"
#include "Player.hpp"

std::vector<Platform*> Platform::allInstances = {};

Platform::Platform(float x, int y, int width, int height) : m_x(x), m_y(y), m_width(width), m_height(height), m_hb(Hitbox(m_x, m_y, m_width, m_height)) {
    allInstances.push_back(this);
}

//DUMMY PLATFORM
Platform::Platform() : m_x(0), m_y(0), m_width(0), m_height(0), m_hb(Hitbox(m_x, m_y, m_width, m_height)) {}

bool Platform::moveLeft(float speed) {
    m_x -= speed;
    m_hb.move(-speed, 0);

    
    if (std::any_of(Player::allInstances.begin(), Player::allInstances.end(), [this](Player *p){return p->getHitBox().isColliding(getHitBox());})) {
        return false;
    }
    return true;

}

bool Platform::movePlatforms(float speed) {
    std::vector<Platform*> temp;
    bool alive = true;
    for(Platform *p : allInstances) { 
        alive = p->moveLeft(speed) && alive;

        if(p->m_x + p->m_width >= 0){
            temp.push_back(p);
        }else{
            delete p;
        }
    }    
    allInstances = temp;
    return alive;

}

std::vector<Platform*> Platform::getAllInstances() {
    std::vector<Platform*> copy_instances(allInstances);       
    return copy_instances;        
}