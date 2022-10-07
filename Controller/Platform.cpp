#include "Platform.hpp"

#include <algorithm>

std::vector<Platform*> Platform::allInstances = {};

Platform::Platform(float x, int y, int width, int height) : m_x(x), m_y(y), m_width(width), m_height(height), hb(Hitbox(m_x, m_y, m_width, m_height)) {
    allInstances.push_back(this);
}

void Platform::movePlatforms(float speed) {
    std::for_each(allInstances.begin(), allInstances.end(), [speed](Platform* p){p->setX(p->getX() - speed);});
    std::vector<Platform*> temp = {};
    std::copy_if(allInstances.begin(), allInstances.end(), std::back_inserter(temp), [](Platform* p){return p->m_x + p->m_width >= 0;});
    allInstances = temp;
}

void Platform::movePlatforms(int speed) {
    movePlatforms((float)speed);
}