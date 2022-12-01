#include "GraphicComponent.hpp"
#include "GameManager.hpp"
#include "RectangleEntity.hpp"
#include <SFML/Graphics.hpp>
#include <filesystem>

GraphicComponent::GraphicComponent(
    std::vector<std::filesystem::path> &filesystem_path)
    : m_paths(filesystem_path) {
  loadAssets();
  m_current_animation_frame = 0;
}

void GraphicComponent::loadAssets() {
  m_textures.resize(m_paths.size());
  for (unsigned long i = 0; i < m_paths.size(); i++) {
    m_textures[i].loadFromFile(m_paths[i]);
  }
}

void GraphicComponent::nextSprite() {
  m_current_animation_frame += 1;
  if (m_current_animation_frame >= m_textures.size()) {
    m_current_animation_frame = 0;
  }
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
  sprite.setTexture(m_textures[m_current_animation_frame], true);
  sprite.setPosition(entity.getX() * scale.x, entity.getY() * scale.y);

  sf::FloatRect size = sprite.getGlobalBounds();
  sprite.scale(entity.getWidth() * scale.x / size.width,
               entity.getHeight() * scale.y / size.height);

  return sprite;
}
