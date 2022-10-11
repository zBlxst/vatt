// -*- lsst-c++ -*-

#ifndef HITBOX_INCLUDED
#define HITBOX_INCLUDED

#define LOCATION_FROM_HITBOX \
    float getX() { \
        return m_hb.getX(); \
    } \
    \
    void setX(float x) { \
        m_hb.setX(x); \
    } \
    \
    float getY() { \
        return m_hb.getY(); \
    } \
    \
    void setY(float y) { \
        m_hb.setY(y); \
    } \
    \
    float getWidth() { \
        return m_hb.getWidth(); \
    } \
    \
    void setWidth(float width) { \
        m_hb.setWidth(width); \
    } \
    \
    float getHeight() { \
        return m_hb.getHeight(); \
    } \
    \
    void setHeight(float height) { \
        m_hb.setHeight(height); \
    } \
    \
    float getRight(){ \
        return m_hb.getX() + m_hb.getWidth(); \
    } \
    \
    float getBottom() { \
        return m_hb.getY() + m_hb.getHeight(); \
    } \
    \
    Hitbox getHitBox() { \
        return m_hb; \
    }

#include <vector>

class Hitbox {
    private:

    float m_x;
    float m_y;
    float m_width;
    float m_height;

    public:
    Hitbox(float x, float y, float width, float height);

    bool isColliding(Hitbox other);
    
    void move(float x, float y);

    float getX() {
        return m_x;
    }

    void setX(float x) {
        m_x = x;
    }

    float getY() {
        return m_y;
    }

    void setY(float y) {
        m_y = y;
    }

    float getWidth() {
        return m_width;
    }

    void setWidth(float width) {
        m_width = width;
    }

    float getHeight() {
        return m_height;
    }

    void setHeight(float height) {
        m_height = height;
    }

};

#endif