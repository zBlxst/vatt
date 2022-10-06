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

    int get_x() {
        return m_x;
    }

    void set_x(int x) {
        m_x = x;
    }

    int get_y() {
        return m_y;
    }

    void set_y(int y) {
        m_y = y;
    }

};






#endif