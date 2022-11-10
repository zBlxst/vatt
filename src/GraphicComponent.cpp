#include "GraphicComponent.hpp"
#include "RectangleEntity.hpp"
#include <SFML/Graphics.hpp>
#include <filesystem>

GraphicComponent::GraphicComponent(const filesystem_path &path) : m_path(path) {
  loadAssets();
}

void GraphicComponent::loadAssets() {
  // for now we assume that the graphic component only has a single sprite and a
  // single texture to load
  m_texture.loadFromFile(m_path);
}

const sf::Sprite GraphicComponent::getSprite(const RectangleEntity &entity,
                                             const sf::Vector2d &scale) const {
  sf::Sprite sprite;
  sprite.setTexture(m_texture, true);
  sprite.setPosition(entity.getX() * scale.x, entity.getY() * scale.y);

  sf::FloatRect size = sprite.getGlobalBounds();
  sprite.scale(entity.getWidth() * scale.x / size.width,
               entity.getHeight() * scale.y / size.height);

  return sprite;
}