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
    virtual sf::Sprite getScaledSprite(sf::FloatRect scaled_rect) const = 0;

    public:
    // made public temporarily
    sf::FloatRect scale(sf::RenderWindow &window);
    bool isColliding(const RectangleEntity &other) const;

    void move(float x, float y);

    float getX() const;
    void setX(float x);
    float getY() const;
    void setY(float y);

    float getWidth() const;
    void setWidth(float width);
    float getHeight() const;
    void setHeight(float height);
<<<<<<< HEAD
    float getRight();
    float getBottom();
    
=======
    float getRight() const;
    float getBottom() const;
>>>>>>> 1f13174 (sauvegarde provisoire (intermédiaire))

    sf::Sprite getSprite(sf::RenderWindow &window) const{
        sf::FloatRect scaled_rect = scale(window);
        return getScaledSprite(scaled_rect);
    }
    

};

#endif
