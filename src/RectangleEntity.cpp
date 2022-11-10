// -*- lsst-c++ -*-

#include "RectangleEntity.hpp"
#include "GameManager.hpp"

bool RectangleEntity::isColliding(const RectangleEntity &other) const {
    return m_x + m_width >= other.getX() && m_y + m_height >= other.getY() && other.getX() + other.getWidth() >= m_x && other.getY() + other.getHeight() >= m_y;
}

void RectangleEntity::move(double x, double y) {
    m_x += x;
    m_y += y;
}

double RectangleEntity::getX() const {
    return m_x;
}

void RectangleEntity::setX(double x) {
    m_x = x;
}

double RectangleEntity::getY() const {
    return m_y;
}

void RectangleEntity::setY(double y) {
    m_y = y;
}

double RectangleEntity::getWidth() const {
    return m_width;
}

void RectangleEntity::setWidth(double width) {
    m_width = width;
}

double RectangleEntity::getHeight() const {
    return m_height;
}

void RectangleEntity::setHeight(double height) {
    m_height = height;
}

double RectangleEntity::getRight() const {
    return m_x + m_width;
}

double RectangleEntity::getBottom() const {
    return m_y + m_height;
}

sf::FloatRect RectangleEntity::scale(sf::RenderWindow &window) const {
    sf::Vector2u windowSize = window.getSize();
    double scale_X = (double)windowSize.x / GameManager::TOTAL_HORIZONTAL_DIV;
    double scale_Y = (double)windowSize.y / GameManager::TOTAL_VERTICAL_DIV;
    return sf::FloatRect(scale_X * m_x, scale_Y * m_y, scale_X * m_width, scale_Y * m_height);
}

sf::Sprite RectangleEntity::getSprite(sf::RenderWindow &window)  {
    sf::FloatRect scaled_rect = scale(window);
    return getScaledSprite(scaled_rect);
}

const double epsilon = 1e-5;

bool RectangleEntity::isJustAbove(const RectangleEntity &other) const {
    return m_y < other.getY() - m_height &&
            m_y >= other.getY() - m_height - epsilon;
}

void RectangleEntity::putJustAbove(const RectangleEntity &other) {
    m_y = other.getY() - m_height - epsilon;
}
void RectangleEntity::putJustBelow(const RectangleEntity &other) {
    m_y = other.getBottom() + epsilon;
}