#ifndef _GRAPHIC_COMPONENT_HPP
#define _GRAPHIC_COMPONENT_HPP

#include "Component.hpp"
#include <SFML/Graphics.hpp>
#include <Transform.hpp>
#include <filesystem>

class RectangleEntity;

namespace sf {
typedef sf::Vector2<double> Vector2d;
}

#ifdef _WIN32
typedef std::string filesystem_path;
#else
typedef std::filesystem::path filesystem_path;
#endif

class GraphicComponent : public Component {

public:
  GraphicComponent(const filesystem_path &path);

  Transform m_transform;

  const sf::Sprite getSprite(const RectangleEntity &entity,
                             const sf::Vector2d &scale) const;

private:
  const filesystem_path &m_path;
  sf::Texture m_texture;

  void loadAssets();
};

#endif