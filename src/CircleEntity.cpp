// -*- lsst-c++ -*-

#include "CircleEntity.hpp"
#include "GameManager.hpp"

bool CircleEntity::isColliding(const RectangleEntity &other) const {
  double r_x = other.getX();
  double r_y = other.getY();
  double r_w = other.getWidth();
  double r_h = other.getHeight();

  if (m_x < r_x) {
    if (m_y < r_y) {
      return pow(m_radius, 2) >= pow(m_x - r_x, 2) + pow(m_y - r_y, 2);
    } else if (m_y > r_y + r_h) {
      return pow(m_radius, 2) >= pow(m_x - r_x, 2) + pow(m_y - r_y - r_h, 2);
    } else {
      return m_radius >= r_x - m_x;
    }
  } else if (m_x > r_x + r_w) {
    if (m_y < r_y) {
      return pow(m_radius, 2) >= pow(m_x - r_x - r_w, 2) + pow(m_y - r_y, 2);
    } else if (m_y > r_y + r_h) {
      return pow(m_radius, 2) >=
             pow(m_x - r_x - r_w, 2) + pow(m_y - r_y - r_h, 2);
    } else {
      return m_radius >= m_x - r_x - r_w;
    }
  } else {
    if (m_y < r_y) {
      return m_radius >= r_y - m_y;
    } else if (m_y > r_y + r_h) {
      return m_radius >= m_y - r_y - r_h;
    } else {
      return true;
    }
  }
}

void CircleEntity::move(double x, double y) {
  m_x += x;
  m_y += y;
}

double CircleEntity::getX() const { return m_x; }

void CircleEntity::setX(double x) { m_x = x; }

double CircleEntity::getY() const { return m_y; }

void CircleEntity::setY(double y) { m_y = y; }

double CircleEntity::getRadius() const { return m_radius; }

void CircleEntity::setRadius(double radius) { m_radius = radius; }

double CircleEntity::getRight() const { return m_x + m_radius; }

sf::CircleShape CircleEntity::getCircleShape(sf::RenderWindow &window) const {
  sf::Vector2u windowSize = window.getSize();
  double scale_X = (double)windowSize.x / GameManager::TOTAL_HORIZONTAL_DIV;
  double scale_Y = (double)windowSize.y / GameManager::TOTAL_VERTICAL_DIV;
  sf::CircleShape circle;
  circle.setRadius(m_radius);
  circle.setPointCount(20);
  circle.setOutlineColor(sf::Color(220, 220, 0, 255));
  circle.setFillColor(sf::Color(220, 220, 0, 255));
  circle.setOutlineThickness(2);
  circle.setPosition(scale_X * m_x, scale_Y * m_y);

  return circle;
}
