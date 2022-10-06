#include "hitbox.hpp"

std::vector <Hitbox*> Hitbox::allInstances;

Hitbox::Hitbox(int x, int y, int width, int height) {
    m_x = x;
    m_y = y;
    m_width = width;
    m_height = height;

    allInstances.push_back(this);
}

bool Hitbox::isColliding(Hitbox other) {
    return m_x + m_width >= other.getX() && m_y + m_height >= other.getY() && other.getX() + other.getWidth() >= m_x && other.getY() + other.getHeight() >= m_y;
}
