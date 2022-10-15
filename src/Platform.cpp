// -*- lsst-c++ -*-

#include "Platform.hpp"
#include "Player.hpp"
#include <cmath>
#include <iostream>

sf::Texture Platform::platform_texture;

void Platform::loadAssets(){
    //https://www.flaticon.com/free-icons/wall Wall icons created by Smashicons - Flaticon<
    Platform::platform_texture.loadFromFile("assets/brickwall.jpg");
    Platform::platform_texture.setRepeated(true);
}

Platform::Platform(float x, float y, float width, float height) : RectangleEntity(x, y, width, height) {
    m_sprite.setTexture(Platform::platform_texture);
}
Platform Platform::dummyPlatform() { return Platform(0,0,0,0); }

sf::Sprite Platform::getScaledSprite(sf::FloatRect scaled_rect) {
    sf::Sprite sprite = m_sprite;
    sprite.setPosition(scaled_rect.left, scaled_rect.top);
    sprite.setTextureRect({0, 0, (int)scaled_rect.width, (int)scaled_rect.height});
    return sprite;
}