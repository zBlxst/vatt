// -*- lsst-c++ -*-

#ifndef PLATFORM_INCLUDED
#define PLATFORM_INCLUDED

#include "RectangleEntity.hpp"
#ifdef _DEBUG
#include <iostream>
#endif

class Board;

class Platform : public RectangleEntity {
    private:
    static sf::Texture platform_texture;    
    sf::Sprite m_sprite;
    
    protected:
    sf::Sprite getScaledSprite(sf::FloatRect scaled_rect) override;

    public:    
    Platform(double x, double y, double width, double height);

    static void loadAssets();

    static double constexpr PLATFORM_HEIGHT = 20.0;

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

#ifdef _DEBUG
inline std::ostream &operator<<(std::ostream &os, const Platform &rhs){
    os << "Platform{" << std::to_string(rhs.getX()) << ";" << std::to_string(rhs.getY())
         << ";" << std::to_string(rhs.getWidth()) << ";" << std::to_string(rhs.getHeight()) << "}";
    return os;
}
#endif

#endif

