#ifndef _CIRCLE_ENTITY_HPP_
#define _CIRCLE_ENTITY_HPP_

#include <GameObject.hpp>
#include <RectangleEntity.hpp>
#include <SFML/Graphics.hpp>

class RectangleEntity;

/**
 * A circle entity is a physical game object whose
 * shape is a circle.
 *
 * This class must be inherited.
 */
class CircleEntity : public GameObject {

private:
  double m_x;
  double m_y;
  double m_radius;

protected:
  /**
   * Construct a new circle entity. Arguments are self-explanatory.
   * All values should be given in game unit.
   */
  CircleEntity(double x, double y, double radius)
      : m_x(x), m_y(y), m_radius(radius) {}

public:
  /**
   * Get the circle shape that should be drawn in 'window' to
   * display the object.
   */
  sf::CircleShape getCircleShape(sf::RenderWindow &window) const;

  /**
   * Indicate whether this entity is colliding with the specified
   * RectangleEntity.
   */
  bool isColliding(const RectangleEntity &other) const;
  /**
   * Move the entity by the specified offset.
   *
   * @param x,y The offset, in game unit.
   */
  void move(double x, double y);

  /**
   * Get the X (horizontal) position of the entity, in game unit.
   */
  double getX() const;
  /**
   * Set the X (horizontal) position of the entity, in game unit.
   */
  void setX(double x);
  /**
   * Get the Y (vertical) position of the entity, in game unit.
   */
  double getY() const;
  /**
   * Set the Y (vertical) position of the entity, in game unit.
   */
  void setY(double y);
  /**
   * Get the radius of the object, in game unit.
   */
  double getRadius() const;
  /**
   * Set the radius of the object, in game unit.
   */
  void setRadius(double radius);
  /**
   * Convenience method to get the right position of the entity, in game unit.
   * Equivalent to @code{.cpp} getX() + getRadius() @endcode
   */
  double getRight() const;
};

#ifdef _DEBUG
inline std::ostream &operator<<(std::ostream &os, const CircleEntity &rhs) {
  os << "Entity{" << std::to_string(rhs.getX()) << ";"
     << std::to_string(rhs.getY()) << ";" << std::to_string(rhs.getRadius())
     << "}";
  return os;
}
#endif

#endif
