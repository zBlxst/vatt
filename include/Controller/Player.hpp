#ifndef PLAYER_INCLUDED
#define PLAYER_INCLUDED

#include "Hitbox.hpp"
#include "Platform.hpp"

class Player {
    private:
    int m_x;
    float m_y;
    int m_width;
    int m_height;
    double m_speed_y;
    static double constexpr BASE_JUMP_HEIGHT = 0.5;

    Hitbox m_hb;
    bool isOnAPlatform();
    void fall(float new_y);
    /**
     * @brief Returns true if the player is colliding any of the platforms.
     * 
     * @param platform If provided, and the player is in collision with a platform,
     * the pointer will be assigned the collided platform.
    */
    bool isCollidingPlatform(Platform *platform);
   
    public:
    static std::vector<Player*> allInstances;
    Player(int x, int y, int width, int height);

    int getX() {
        return m_x;
    }

    void setX(int x) {
        m_x = x;
    }

    int getY() {
        return (int) m_y;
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

    Hitbox getHitBox() {
        return m_hb;
    }

    /**
     * @brief Make the player jump.
     * 
     * @param power Between 0 and 1 (proportion of the player's max jump power)
     */
    void jump(double power);
    void tick(double elapsed, float pixelPerVerticalMeter);


};






#endif