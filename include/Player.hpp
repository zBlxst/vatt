// -*- lsst-c++ -*-

#ifndef PLAYER_INCLUDED
#define PLAYER_INCLUDED

#include "RectangleEntity.hpp"
#include "Platform.hpp"
#include "Board.hpp"
#include "GraphicComponent.hpp"

class Player : public RectangleEntity {
    private:
    const float m_base_height;    
    int m_player_id = -1;
    float m_gliding = 0;
    bool m_fall_rolling = false;
    bool m_rolling = false;
    double m_speed_y;

    static sf::Texture player_texture;
    sf::Sprite m_sprite;

    void fall(Board &board, float new_y);

    protected:
    sf::Sprite getScaledSprite(sf::FloatRect scaled_rect) override;

    public:    
    Player(float x, float y, float width, float height);

    static void loadAssets();
  
    /**
     * @brief Initial vertical speed when initiating a jump.
     * Unit: percentage of the speed needed to vertically cross the board in a second.
     * 
     */
    static double constexpr BASE_JUMP_SPEED = 0.4;
    /**
     * @brief Glide power, in percentage of the gravity acceleration.
     * 
     */
    static double constexpr BASE_GLIDE_POWER = 0.9;
    /**
     * @brief Maximum gliding duration (in seconds).
     */
    static double constexpr MAX_GLIDE_DURATION = 1.5;
     /**
     * @brief One-time fall speed increase when rolling in the air. This adds to gravity.
     * The fall speed returns to normal when the player stops rolling.
     * Unit: percentage of the speed needed to vertically cross the board in a second.
     */
    static double constexpr ROLL_FALL_SPEED = 0;

    GraphicComponent m_graphic_component;

    /**
     * @brief Creates a new player and append it to allInstances.
     */
    static void createPlayer(float x, float y, float width, float height);
  
    int getPlayerId(){
        return m_player_id;
    }


    /**
     * @brief Makes the player jump (or glide if they are already in the air)
     */
    void startJump(Board &board);

    /**
     * @brief Makes the player stop gliding.
     * 
     * @param board 
     */
    void stopJump(Board &board);

    void startRoll(Board &board);

    void stopRoll(Board &board);

    /**
     * @brief Updates the player depending on the elapsed time (since last update)
     * 
     * @param elapsed 
     * @return false If the player has fallen out the game (true otherwise)
     */
    bool tick(Board &board, double elapsed);
    
};

#endif
