// -*- lsst-c++ -*-

#include "Platform.hpp"
#include "Player.hpp"
#include <cmath>
#ifdef _DEBUG
#include <iostream>
#endif

sf::Texture Platform::platform_texture;

void Platform::loadAssets() {
  // https://www.flaticon.com/free-icons/wall Wall icons created by Smashicons -
  // Flaticon<
  Platform::platform_texture.loadFromFile("assets/brickwall.jpg");
  Platform::platform_texture.setRepeated(true);
}

Platform::Platform(double x, double y, double width, double height)
    : RectangleEntity(x, y, width, height) {
  m_sprite.setTexture(Platform::platform_texture);
}
Platform Platform::dummyPlatform() { return Platform(0, 0, 0, 0); }

sf::Sprite Platform::getScaledSprite(sf::FloatRect scaled_rect) {
  m_sprite.setPosition(scaled_rect.left, scaled_rect.top);
  m_sprite.setTextureRect(
      {0, 0, (int)scaled_rect.width, (int)scaled_rect.height});
  return m_sprite;
}

sf::Sprite Platform::getSprite(sf::RenderWindow &window) {
  return RectangleEntity::getSprite(window);
}
