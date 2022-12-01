// -*- lsst-c++ -*-

#ifndef _GRAPHIC_COMPONENT_HPP
#define _GRAPHIC_COMPONENT_HPP

#include "Component.hpp"
#include <SFML/Graphics.hpp>
#include <Transform.hpp>
#include <filesystem>
#include <string>

class RectangleEntity;

namespace sf {
typedef sf::Vector2<double> Vector2d;
}

#ifdef _WIN32
typedef std::string filesystem_path;
#else
typedef std::string filesystem_path;
#endif

/**
 * This component provides a method to display
 * a RectangleEntity.
 * Game objects that are not RectangleEntities
 * should use another component to display themselves.
 *
 */
class GraphicComponent : public Component {

public:
  /**
   * Construct a new GraphicComponent object
   *
   * @param path The path of the texture that will appear
   * at the location of the rectangle entity to display.
   */
  GraphicComponent(std::vector<std::filesystem::path> &);

  // tells the graphicComponent to change sprite
  void nextSprite();

  /**
   * Return the sprite that will be drawn to display
   * the rectangle entity.
   *
   * @param entity The rectangle entity to display.
   * @param window The window the entity will be displayed in.
   */
  const sf::Sprite getSprite(const RectangleEntity &entity,
                             const sf::RenderWindow &window) const;

private:
  /**
   * Return a vector to scale the rectangle entity.
   * The vector gives the factors to convert the entity
   * coordinates from game coordinates to window coordinates.
   */
  const sf::Vector2d getScale(const sf::RenderWindow &window) const;
  std::vector<std::filesystem::path> m_paths;
  std::vector<sf::Texture> m_textures;

  /// Load the texture.
  void loadAssets();

  // enable the object to keep track of which sprite is the current one to
  // display
  unsigned long m_current_animation_frame;
};

#endif
