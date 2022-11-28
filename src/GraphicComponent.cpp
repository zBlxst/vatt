#include "GraphicComponent.hpp"
#include "GameManager.hpp"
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

const sf::Vector2d
GraphicComponent::getScale(const sf::RenderWindow &window) const {
  const sf::Vector2u windowSize = window.getSize();
  double scale_X = (double)windowSize.x / GameManager::TOTAL_HORIZONTAL_DIV;
  double scale_Y = (double)windowSize.y / GameManager::TOTAL_VERTICAL_DIV;

  return sf::Vector2d(scale_X, scale_Y);
}

const sf::Sprite
GraphicComponent::getSprite(const RectangleEntity &entity,
                            const sf::RenderWindow &window) const {

  const sf::Vector2d scale = getScale(window);

  sf::Sprite sprite;
  sprite.setTexture(m_texture, true);
  sprite.setPosition(entity.getX() * scale.x, entity.getY() * scale.y);

  sf::FloatRect size = sprite.getGlobalBounds();
  sprite.scale(entity.getWidth() * scale.x / size.width,
               entity.getHeight() * scale.y / size.height);

  return sprite;
}
