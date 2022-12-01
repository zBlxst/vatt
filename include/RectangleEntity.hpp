#ifndef _RECTANGLE_ENTITY_HPP_
#define _RECTANGLE_ENTITY_HPP_

#include <GameObject.hpp>
#include <GraphicComponent.hpp>
#include <PlaneEntity.hpp>
#include <SFML/Graphics.hpp>

class PlaneEntity;

/**
 * A rectangle entity is a physical game object whose
 * shape is an axis-aligned rectangle.
 *
 * This class must be inherited.
 */
class RectangleEntity : public GameObject {

private:
  double m_x;
  double m_y;
  double m_width;
  double m_height;

protected:
  /**
   * Construct a new Rectangle Entity object
   *
   * @param texture_path The path of the texture that the entity will use to
   * display.
   * @param x,y,width,height Self-explanatory. All values must be given in game
   * unit.
   */
  RectangleEntity(std::vector<std::filesystem::path> &texture_path, double x,
                  double y, double width, double height);

public:
  GraphicComponent m_graphic_component;
  void move(double x, double y);

  /**
   * Indicate whether this entity is colliding with the specified
   * RectangleEntity.
   */
  bool isColliding(const RectangleEntity &other) const;

  /**
   * Get the sprite to display the entity in 'window'.
   */
  const sf::Sprite getSprite(const sf::RenderWindow &window) const;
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
   * Get the Y (vertical) position of the entity, in game unit.
   */
  void setY(double y);
  /**
   * Get the width of the entity, in game unit.
   */
  double getWidth() const;
  /**
   * Set the width of the entity, in game unit.
   */
  void setWidth(double width);
  /**
   * Get the height of the entity, in game unit.
   */
  double getHeight() const;
  /**
   * Set the height of the entity, in game unit.
   */
  void setHeight(double height);
  /**
   * Convenience method to get the right position of the entity, in game unit.
   * Equivalent to @code{.cpp} getX() + getWidth() @endcode
   */
  double getRight() const;
  /**
   * Convenience method to get the right position of the entity, in game unit.
   * Equivalent to @code{.cpp} getY() + getHeight() @endcode
   */
  double getBottom() const;
  /**
   * Put this entity just above the given plane entity, such that
   * they do not collide when this method returns.
   */
  void putJustAbove(const PlaneEntity &other);
  /**
   * Put this entity just below the given plane entity, such that
   * they do not collide when this method returns.
   */
  void putJustBelow(const PlaneEntity &other);
  /**
   * Indicate whether this entity is just above the given plane entity.
   */
  bool isJustAbove(const PlaneEntity &other) const;
};

#ifdef _DEBUG
inline std::ostream &operator<<(std::ostream &os, const RectangleEntity &rhs) {
  os << "Entity{" << std::to_string(rhs.getX()) << ";"
     << std::to_string(rhs.getY()) << ";" << std::to_string(rhs.getWidth())
     << ";" << std::to_string(rhs.getHeight()) << "}";
  return os;
}
#endif

#endif
