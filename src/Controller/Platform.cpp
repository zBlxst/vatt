#include "Platform.hpp"

#include <algorithm>
#include <mutex>

std::mutex inst_mutex;
std::vector<Platform*> Platform::allInstances = {};

Platform::Platform(float x, int y, int width, int height) : m_x(x), m_y(y), m_width(width), m_height(height), hb(Hitbox(m_x, m_y, m_width, m_height)) {
    inst_mutex.lock();
    allInstances.push_back(this);
    inst_mutex.unlock();
}

void Platform::movePlatforms(float speed) {
    inst_mutex.lock();
    std::for_each(allInstances.begin(), allInstances.end(), [speed](Platform* p){p->setX(p->getX() - speed);});
    std::vector<Platform*> temp = {};
    std::copy_if(allInstances.begin(), allInstances.end(), std::back_inserter(temp), [](Platform* p){return p->m_x + p->m_width >= 0;});
    inst_mutex.unlock();
    allInstances = temp;
}

void Platform::movePlatforms(int speed) {
    movePlatforms((float)speed);
}

std::vector<Platform*> Platform::getAllInstances() {
    inst_mutex.lock();    
    std::vector<Platform*> copy_instances(allInstances);       
    inst_mutex.unlock();

    return copy_instances;        
}