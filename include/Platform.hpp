// -*- lsst-c++ -*-

#ifndef PLATFORM_INCLUDED
#define PLATFORM_INCLUDED

#include "RectangleEntity.hpp"

class Board;

class Platform : public RectangleEntity {
    private:
    static sf::Texture platform_texture;    
    sf::Sprite m_sprite;
    
    protected:
    sf::Sprite getScaledSprite(sf::FloatRect scaled_rect) const override;

    public:    
    Platform(float x, float y, float width, float height);

    static void loadAssets();

    static float constexpr PLATFORM_HEIGHT = 20.0;

    /**
     * @brief Creates a dummy platform.
     * Useful to initialize a valid pointer to a platform.
     * 
     * @return Platform 
     */
    static Platform dummyPlatform();

    /**
     * @brief Generates further platforms using a pseudo-random algorithm, until
     * an incoming distance twice as wide as the board width is populated.
     * The generated platforms are (supposed to be) guaranteed to be reachable by
     * jumping from the preceding platforms. 
     * @param board 
     */
    static Platform nextPlatform(Platform &previousPlatform, Board &board);
    
    sf::Sprite getSprite(sf::RenderWindow &window) { return RectangleEntity::getSprite(window); }
};

#endif

