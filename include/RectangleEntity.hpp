#ifndef _RECTANGLE_ENTITY_HPP_
#define _RECTANGLE_ENTITY_HPP_

#include <SFML/Graphics.hpp>

class RectangleEntity {

    private:
    float m_x;
    float m_y;
    float m_width;
    float m_height;

    protected:
    RectangleEntity(float x, float y, float width, float height) : m_x(x), m_y(y), m_width(width), m_height(height) {}
    virtual sf::Sprite getScaledSprite(sf::FloatRect scaled_rect) = 0;

    public:

    // made public temporarily
    sf::FloatRect scale(sf::RenderWindow &window);

    bool isColliding(RectangleEntity &other);
    void move(float x, float y);

    float getX();
    void setX(float x);
    float getY();
    void setY(float y);

    float getWidth();
    void setWidth(float width);
    float getHeight();
    void setHeight(float height);
    float getRight();
    float getBottom();
    

    sf::Sprite getSprite(sf::RenderWindow &window){
        sf::FloatRect scaled_rect = scale(window);
        return getScaledSprite(scaled_rect);
    }
    

};

#endif
