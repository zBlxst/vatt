// -*- lsst-c++ -*-

#ifndef _COLLECTIBLE_HPP_
#define _COLLECTIBLE_HPP_

#include "CircleEntity.hpp"

/**
 * An entity that can be collected by the user. *
 */
class Collectible : public CircleEntity {

public:
  Collectible(double x, double y, double radius);
  /// Whether the entity has been collected.
  bool collected = false;
};

#endif
