// -*- lsst-c++ -*-

#include "Hitbox.hpp"

Hitbox::Hitbox(float x, float y, float width, float height) : m_x(x), m_y(y), m_width(width), m_height(height){}


bool Hitbox::isColliding(Hitbox other) {
    return m_x + m_width >= other.getX() && m_y + m_height >= other.getY() && other.getX() + other.getWidth() >= m_x && other.getY() + other.getHeight() >= m_y;
}

void Hitbox::move(float x, float y) {
    m_x += x;
    m_y += y;
}
