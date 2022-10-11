// -*- lsst-c++ -*-

#include "Platform.hpp"
#include "Player.hpp"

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

        if(p.getRight() >= 0){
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