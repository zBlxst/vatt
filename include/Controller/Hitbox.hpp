#ifndef HITBOX_INCLUDED
#define HITBOX_INCLUDED

#include <vector>

class Hitbox {
    private:

    float m_x;
    float m_y;
    int m_width;
    int m_height;

    public:
    Hitbox(float x, float y, int width, int height);

    bool isColliding(Hitbox other);
    
    void move(float x, float y);

    int getX() {
        return (int) m_x;
    }

    void setX(float x) {
        m_x = x;
    }

    int getY() {
        return (int)m_y;
    }

    void setY(float y) {
        m_y = y;
    }

    int getWidth() {
        return m_width;
    }

    void setWidth(int width) {
        m_width = width;
    }

    int getHeight() {
        return m_height;
    }

    void setHeight(int height) {
        m_height = height;
    }

};



#endif