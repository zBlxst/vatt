#ifndef PLAYER_INCLUDED
#define PLAYER_INCLUDED

class Player {
    private:
    int m_x;
    int m_y;


    public:
    Player();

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