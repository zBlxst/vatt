// -*- lsst-c++ -*-

#ifndef PLAYER_INCLUDED
#define PLAYER_INCLUDED

#include "RectangleEntity.hpp"
#include "Platform.hpp"
#include "Board.hpp"
#include "GraphicComponent.hpp"

class Player : public RectangleEntity {
    private:
    const double m_base_height;    
    int m_player_id = -1;
    double m_gliding = 0;
    bool m_fall_rolling = false;
    bool m_rolling = false;
    double m_speed_y;

    static sf::Texture player_texture;
    sf::Sprite m_sprite;

    void fall(Board &board, double new_y);

    protected:
    sf::Sprite getScaledSprite(sf::FloatRect scaled_rect) override;

    public:    
    Player(double x, double y, double width, double height);

    static void loadAssets();
  
    /**
     * @brief Initial vertical speed when initiating a jump (in vertical div per second)
     * 
     */
    static double constexpr BASE_JUMP_SPEED = 0.4 * Board::TOTAL_VERTICAL_DIV;
    /**
     * @brief Glide power, in vertical div per second square
     * 
     */
    static double constexpr BASE_GLIDE_POWER = 0.9 * Board::GRAVITY_ACCELERATION;
    /**
     * @brief Maximum gliding duration (in seconds).
     */
    static double constexpr MAX_GLIDE_DURATION = 1.5;
     /**
     * @brief One-time fall speed increase when rolling in the air. This adds to gravity.
     * The fall speed returns to normal when the player stops rolling, in vertical div per second
     */
    static double constexpr ROLL_FALL_SPEED = 0 * Board::TOTAL_VERTICAL_DIV;

<<<<<<< HEAD
    GraphicComponent m_graphic_component;

    /**
     * @brief Creates a new player and append it to allInstances.
     */
    static void createPlayer(float x, float y, float width, float height);
  
    int getPlayerId(){
=======
    int getPlayerId() const{
>>>>>>> 9214b69 (intermédiaire - problèmes d'affichage)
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
