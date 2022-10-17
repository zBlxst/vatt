// -*- lsst-c++ -*-

#ifndef PLAYER_INCLUDED
#define PLAYER_INCLUDED

#include "RectangleEntity.hpp"
#include "Platform.hpp"
#include "Board.hpp"
#include "GraphicComponent.hpp"

class Player : public RectangleEntity {
    private:     
    int m_player_id = -1;
    double m_speed_y;
    static sf::Texture player_texture;
    sf::Sprite m_sprite;

    void fall(Board &board, float new_y);

    protected:
    sf::Sprite getScaledSprite(sf::FloatRect scaled_rect) override;

    public:    
    Player(float x, float y, float width, float height);

    static void loadAssets();
  
    static double constexpr BASE_JUMP_HEIGHT = 0.7;

    GraphicComponent m_graphic_component;

    /**
     * @brief Creates a new player and append it to allInstances.
     */
    static void createPlayer(float x, float y, float width, float height);
  
    int getPlayerId(){
        return m_player_id;
    }


    /**
     * @brief Make the player jump.
     * 
     * @param power Between 0 and 1 (proportion of the player's max jump power)
     */
    void jump(Board &board, double power);

    /**
     * @brief Updates the player depending on the elapsed time (since last update)
     * 
     * @param elapsed 
     * @return false If the player has fallen out the game (true otherwise)
     */
    bool tick(Board &board, double elapsed);
    
};

#endif
