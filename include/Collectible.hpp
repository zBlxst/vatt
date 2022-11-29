// -*- lsst-c++ -*-

#ifndef _COLLECTIBLE_HPP_
#define _COLLECTIBLE_HPP_

#include "CircleEntity.hpp"

class Collectible : public CircleEntity {

public:
  Collectible(double x, double y, double radius);
  bool collected = false;
};

#endif
