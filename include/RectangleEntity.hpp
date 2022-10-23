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
    bool isColliding(const RectangleEntity &other) const;
    void move(double x, double y);

    double getX() const;
    void setX(double x);
    double getY() const;
    void setY(double y);

    double getWidth() const;
    void setWidth(double width);
    double getHeight() const;
    void setHeight(double height);
    double getRight() const;
    double getBottom() const;

    void putJustAbove(const RectangleEntity &other);
    void putJustBelow(const RectangleEntity &other);
    bool isJustAbove(const RectangleEntity &other) const;

    sf::Sprite getSprite(sf::RenderWindow &window) const{
        sf::FloatRect scaled_rect = scale(window);
        return getScaledSprite(scaled_rect);
    }
    

};

#ifdef _DEBUG
inline std::ostream &operator<<(std::ostream &os, const RectangleEntity &rhs){
    os << "Entity{" << std::to_string(rhs.getX()) << ";" << std::to_string(rhs.getY())
         << ";" << std::to_string(rhs.getWidth()) << ";" << std::to_string(rhs.getHeight()) << "}";
    return os;
}
#endif

#endif
