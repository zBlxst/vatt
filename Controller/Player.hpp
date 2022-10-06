#ifndef PLAYER_INCLUDED
#define PLAYER_INCLUDED

#include "Hitbox.hpp"

class Player {
    private:
    int m_x;
    int m_y;
    int m_width;
    int m_height;

    Hitbox hb;


    public:
    Player(int x, int y, int width, int height);

    int getX() {
        return m_x;
    }

    void setX(int x) {
        m_x = x;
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