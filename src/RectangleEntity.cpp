// -*- lsst-c++ -*-

#include "RectangleEntity.hpp"
#include "Board.hpp"
#include <iostream>

bool RectangleEntity::isColliding(RectangleEntity &other) {
    return m_x + m_width >= other.getX() && m_y + m_height >= other.getY() && other.getX() + other.getWidth() >= m_x && other.getY() + other.getHeight() >= m_y;
}

void RectangleEntity::move(float x, float y) {
    m_x += x;
    m_y += y;
}

float RectangleEntity::getX() {
    return m_x;
}

void RectangleEntity::setX(float x) {
    m_x = x;
}

float RectangleEntity::getY() {
    return m_y;
}

void RectangleEntity::setY(float y) {
    m_y = y;
}

float RectangleEntity::getWidth() {
    return m_width;
}

void RectangleEntity::setWidth(float width) {
    m_width = width;
}

float RectangleEntity::getHeight() {
    return m_height;
}

void RectangleEntity::setHeight(float height) {
    m_height = height;
}

float RectangleEntity::getRight(){
    return m_x + m_width;
}

float RectangleEntity::getBottom(){
    return m_y + m_height;
}

sf::FloatRect RectangleEntity::scale(sf::RenderWindow &window) {
    sf::Vector2u windowSize = window.getSize();
    float scale_X = (float)windowSize.x / Board::TOTAL_HORIZONTAL_DIV;
    float scale_Y = (float)windowSize.y / Board::TOTAL_VERTICAL_DIV;
    return sf::FloatRect(scale_X * m_x, scale_Y * m_y, scale_X * m_width, scale_Y * m_height);
}