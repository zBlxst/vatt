// -*- lsst-c++ -*-

#ifndef _COIN_HPP_
#define _COIN_HPP_

#include "Collectible.hpp"

class Coin : public Collectible {
public:
  Coin(double x, double y);

  static double constexpr COIN_RADIUS = 10.0;
  static double constexpr COIN_SPAWN_HEIGHT = 45.0;
};

#endif
