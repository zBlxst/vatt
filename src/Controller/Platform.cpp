// -*- lsst-c++ -*-

#include "Platform.hpp"
#include "Player.hpp"
#include <iostream>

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

int randInt(int min, int max){
    return min + rand() % (max - min);
}

void Platform::nextPlatform(){

    Platform last_plat = allInstances.back();
    if(last_plat.getX() > 2 * Board::TOTAL_HORIZONTAL_DIV){
        return; //no need to generate
    }
    
    //TODO: compute jump parabola to ensure the platform is reachable.
    int x = last_plat.getRight() + randInt(0, Board::TOTAL_HORIZONTAL_DIV / 10.0);
    int y = randInt(-Board::TOTAL_HORIZONTAL_DIV / 10, Board::TOTAL_VERTICAL_DIV);

    int width = randInt(Board::TOTAL_HORIZONTAL_DIV / 5, Board::TOTAL_HORIZONTAL_DIV / 2);

    Platform::createPlatform(x, y, width, Platform::PLATFORM_HEIGHT);

}