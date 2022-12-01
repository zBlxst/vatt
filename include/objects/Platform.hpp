// -*- lsst-c++ -*-
#ifndef PLATFORM_INCLUDED
#define PLATFORM_INCLUDED

#include "objects/Coin.hpp"
#include "objects/PlaneEntity.hpp"

#include "objects/RectangleEntity.hpp"
class GameManager;

/**
 * A platform is the entity the player will have
 * to jump in not to fall out of the world.
 */
class Platform : public PlaneEntity {

protected:
  virtual void specializeConvexShape(sf::ConvexShape &shape) override;

public:
  /**
   * Construct a new platform. Arguments are self-explanatory.
   * All values must be given in game unit.
   */
  Platform(double x, double y, double width);

  /**
   * Creates a dummy platform.
   * Useful to initialize a valid pointer to a platform.
   * A dummy platform is not intended to be added to the GameManager.
   */
  static Platform dummyPlatform();

#ifdef _TEST
  /// The id of the platform (for debug purposes)
  unsigned int _test_id;
  /// Indicates whether the player should jump at the right of the platform.
  bool _test_should_jump;
  /// The time the player is expected to glide for to land on the next platform.
  double _test_exp_gliding_time;
  /// The time the player is expected to stay in the air before landing on the
  /// next platform.
  double _test_exp_landing_time;
#endif
};

#endif
