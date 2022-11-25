// -*- lsst-c++ -*-

#include "PlaneEntity.hpp"
#include "GameManager.hpp"

bool PlaneEntity::isColliding(const RectangleEntity &other) const {
  return m_x + m_width >= other.getX() && m_y >= other.getY() &&
         other.getX() + other.getWidth() >= m_x &&
         other.getY() + other.getHeight() >= m_y;
}

void PlaneEntity::move(double x, double y) {
  m_x += x;
  m_y += y;
}

double PlaneEntity::getX() const { return m_x; }

void PlaneEntity::setX(double x) { m_x = x; }

double PlaneEntity::getY() const { return m_y; }

void PlaneEntity::setY(double y) { m_y = y; }

double PlaneEntity::getWidth() const { return m_width; }

void PlaneEntity::setWidth(double width) { m_width = width; }

double PlaneEntity::getRight() const { return m_x + m_width; }

sf::ConvexShape PlaneEntity::getConvexShape(sf::RenderWindow &window) const {
  sf::Vector2u windowSize = window.getSize();
  double scale_X = (double)windowSize.x / GameManager::TOTAL_HORIZONTAL_DIV;
  double scale_Y = (double)windowSize.y / GameManager::TOTAL_VERTICAL_DIV;
  sf::ConvexShape platform;
  platform.setPointCount(4);
  platform.setPoint(0, sf::Vector2f(0, 0));
  platform.setPoint(1, sf::Vector2f(scale_X * m_width, 0));
  platform.setPoint(2, sf::Vector2f(scale_X * m_width, 0));
  platform.setOutlineColor(sf::Color(220, 220, 220));
  platform.setOutlineThickness(1);
  platform.setPosition(scale_X * m_x, scale_Y * m_y);

  return platform;
}
