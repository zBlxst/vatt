#include <SFML/Graphics.hpp>
#include <filesystem>
#include "GraphicComponent.hpp"

GraphicComponent::GraphicComponent(std::filesystem::path path): m_path(path) {}

void GraphicComponent::loadAssets() {
    // for now we assume that the graphic component only has a single sprite and a single texture to load
    m_texture.loadFromFile(m_path);
}

sf::Sprite GraphicComponent::getSprite() {
    m_sprite.setTexture(m_texture);
    return m_sprite;
}

sf::Sprite GraphicComponent::getScaledSprite(sf::FloatRect scale_rect) {
    getSprite();
    m_sprite.setPosition(scale_rect.left, scale_rect.top);
    sf::FloatRect size = m_sprite.getGlobalBounds();
    m_sprite.scale(scale_rect.width / size.width, scale_rect.height / size.height);

    return m_sprite;
}
