// -*- lsst-c++ -*-

#ifndef PLATFORM_INCLUDED
#define PLATFORM_INCLUDED

#include "Hitbox.hpp"
#include <vector>
#include <algorithm>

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

    static void nextPlatform();

    LOCATION_FROM_HITBOX;

};

#endif

