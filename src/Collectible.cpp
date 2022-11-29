// -*- lsst-c++ -*-

#include "Collectible.hpp"

Collectible::Collectible(double x, double y, double radius)
    : CircleEntity(x, y, radius), collected(false) {}
