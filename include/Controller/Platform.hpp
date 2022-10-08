#ifndef PLATFORM_INCLUDED
#define PLATFORM_INCLUDED

#include "Hitbox.hpp"
#include <vector>

class Platform {
    private:

    float m_x;
    int m_y;
    int m_width;
    int m_height;

    Hitbox hb;


    void moveLeft(float speed);
    static std::vector<Platform*> allInstances;

    public:
    Platform(float x, int y, int width, int height);

    static std::vector<Platform*> getAllInstances();
    static void movePlatforms(float speed);
    static void movePlatforms(int speed);

    bool m_toBeRemoved;


    int getX() {
        return (int)m_x;
    }

    void setX(float x) {
        m_x = x;
    }

    void setX(int x) {
        m_x = (float)x;
    }

    int getY() {
        return m_y;
    }

    void setY(int y) {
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

    Hitbox getHitBox() {
        return hb;
    }


};






#endif

