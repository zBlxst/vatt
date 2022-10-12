// -*- lsst-c++ -*-

#ifndef PLAYER_INCLUDED
#define PLAYER_INCLUDED

#include "Board.hpp"
#include "Hitbox.hpp"
#include "Platform.hpp"

class Board;

class Player {
    private:     
    int m_player_id = -1;
    double m_speed_y;

    Hitbox m_hb;
    static std::vector<Player> allInstances;

    Player(float x, float y, float width, float height);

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
    static double constexpr BASE_JUMP_HEIGHT = 0.7;

    /**
     * @brief Creates a new player and append it to allInstances.
     */
    static void createPlayer(float x, float y, float width, float height);
    static std::vector<Player> getAllInstances();

    int getPlayerId(){
        return m_player_id;
    }

    LOCATION_FROM_HITBOX;

    /**
     * @brief Make the player jump.
     * 
     * @param power Between 0 and 1 (proportion of the player's max jump power)
     */
    void jump(double power);
    bool tick(double elapsed);

    static bool updatePlayers(double elapsed);

    static Player &getPlayer(int id){
        return allInstances[id];
    }
};

#endif