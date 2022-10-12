// -*- lsst-c++ -*-

#ifndef PLATFORM_INCLUDED
#define PLATFORM_INCLUDED

#include "Hitbox.hpp"
#include <vector>
#include <algorithm>

class Board;

class Platform {
    private:
    Hitbox m_hb;

    bool moveLeft(float speed);
    static std::vector<Platform> allInstances;

    Platform(float x, float y, float width, float height);

    public:
    static float constexpr PLATFORM_HEIGHT = 20.0;

    /**
     * @brief Creates a new platform and append it to allInstances.
     */
    static void createPlatform(float x, float y, float width, float height);
    /**
     * @brief Creates a dummy platform (it is NOT appended to allInstances).
     * Useful to initialize a valid pointer to a platform.
     * 
     * @return Platform 
     */
    static Platform dummyPlatform();

    static std::vector<Platform> getAllInstances();
    /**
     * @brief Move all platforms left by the specified value
     * 
     * @param speed 
     * @return true if the game may continue
     * @return false if the player has been hit by a platform
     */
    static bool movePlatforms(float speed);

    /**
     * @brief Generates further platforms using a pseudo-random algorithm, until
     * an incoming distance twice as wide as the board width is populated.
     * The generated platforms are (supposed to be) guaranteed to be reachable by
     * jumping from the preceding platforms. 
     * @param board 
     */
    static void generatePlatforms(Board board);

    LOCATION_FROM_HITBOX;

};

#endif

