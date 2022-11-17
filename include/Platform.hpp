// -*- lsst-c++ -*-
#ifndef PLATFORM_INCLUDED
#define PLATFORM_INCLUDED

#include "PlaneEntity.hpp"

class GameManager;

class Platform : public PlaneEntity {

public:
  Platform(double x, double y, double width);

  /**
   * @brief Creates a dummy platform.
   * Useful to initialize a valid pointer to a platform.
   *
   * @return Platform
   */
  static Platform dummyPlatform();

#ifdef _TEST
  unsigned int _test_id;
  bool _test_should_jump;
  double _test_exp_gliding_time;
  double _test_exp_landing_time;
#endif
};

#endif
