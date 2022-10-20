// -*- lsst-c++ -*-

#include "RectangleEntity.hpp"
#include "GameManager.hpp"

bool RectangleEntity::isColliding(const RectangleEntity &other) const {
    return m_x + m_width >= other.getX() && m_y + m_height >= other.getY() && other.getX() + other.getWidth() >= m_x && other.getY() + other.getHeight() >= m_y;
}

void RectangleEntity::move(float x, float y) {
    m_x += x;
    m_y += y;
}

float RectangleEntity::getX() const {
    return m_x;
}

void RectangleEntity::setX(float x) {
    m_x = x;
}

float RectangleEntity::getY() const {
    return m_y;
}

void RectangleEntity::setY(float y) {
    m_y = y;
}

float RectangleEntity::getWidth() const {
    return m_width;
}

void RectangleEntity::setWidth(float width) {
    m_width = width;
}

float RectangleEntity::getHeight() const {
    return m_height;
}

void RectangleEntity::setHeight(float height) {
    m_height = height;
}

float RectangleEntity::getRight() const {
    return m_x + m_width;
}

float RectangleEntity::getBottom() const {
    return m_y + m_height;
}

sf::FloatRect RectangleEntity::scale(sf::RenderWindow &window) const {
    sf::Vector2u windowSize = window.getSize();
    float scale_X = (float)windowSize.x / GameManager::TOTAL_HORIZONTAL_DIV;
    float scale_Y = (float)windowSize.y / GameManager::TOTAL_VERTICAL_DIV;
    return sf::FloatRect(scale_X * m_x, scale_Y * m_y, scale_X * m_width, scale_Y * m_height);
}

sf::Sprite RectangleEntity::getSprite(sf::RenderWindow &window) {
    sf::FloatRect scaled_rect = scale(window);
    return getScaledSprite(scaled_rect);
}