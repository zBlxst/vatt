#ifndef HITBOX_INCLUDED
#define HITBOX_INCLUDED

#include <vector>

class Hitbox {
    private:

    int m_x;
    int m_y;
    int m_width;
    int m_height;



    public:
    static std::vector<Hitbox*> allInstances;


    Hitbox(int x, int y, int width, int height);
    Hitbox();
    bool isColliding(Hitbox other);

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



};



#endif