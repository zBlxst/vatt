#ifndef _RECTANGLE_ENTITY_HPP_
#define _RECTANGLE_ENTITY_HPP_

#include <SFML/Graphics.hpp>

class RectangleEntity {

    private:
    double m_x;
    double m_y;
    double m_width;
    double m_height;
    sf::FloatRect scale(sf::RenderWindow &window) const;

    protected:
    RectangleEntity(double x, double y, double width, double height) : m_x(x), m_y(y), m_width(width), m_height(height) {}
    virtual sf::Sprite getScaledSprite(sf::FloatRect scaled_rect) = 0;

    public:
    // made public temporarily
    sf::FloatRect scale(sf::RenderWindow &window);
    bool isColliding(const RectangleEntity &other) const;
    void move(double x, double y);

    double getX() const;
    void setX(double x);
    double getY() const;
    void setY(double y);

<<<<<<< HEAD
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
=======
    double getWidth() const;
    void setWidth(double width);
    double getHeight() const;
    void setHeight(double height);
    double getRight() const;
    double getBottom() const;
>>>>>>> 9214b69 (intermédiaire - problèmes d'affichage)

    sf::Sprite getSprite(sf::RenderWindow &window) {
        sf::FloatRect scaled_rect = scale(window);
        return getScaledSprite(scaled_rect);
    }
    

};

#endif
