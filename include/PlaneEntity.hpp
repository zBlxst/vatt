#ifndef _PLANE_ENTITY_HPP_
#define _PLANE_ENTITY_HPP_

#include <GameObject.hpp>
#include <RectangleEntity.hpp>
#include <SFML/Graphics.hpp>

class RectangleEntity;
class PlaneEntity : public GameObject {

private:
  double m_x;
  double m_y;
  double m_width;

protected:
  PlaneEntity(double x, double y, double width)
      : m_x(x), m_y(y), m_width(width) {}

public:
  // made public temporarily
  sf::ConvexShape getConvexShape(sf::RenderWindow &window) const;

  bool isColliding(const RectangleEntity &other) const;
  void move(double x, double y);

  double getX() const;
  void setX(double x);
  double getY() const;
  void setY(double y);

  double getWidth() const;
  void setWidth(double width);
  double getRight() const;
};

#ifdef _DEBUG
inline std::ostream &operator<<(std::ostream &os, const PlaneEntity &rhs) {
  os << "Entity{" << std::to_string(rhs.getX()) << ";"
     << std::to_string(rhs.getY()) << ";" << std::to_string(rhs.getWidth())
     << "}";
  return os;
}
#endif

#endif
