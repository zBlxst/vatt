// -*- lsst-c++ -*-

#include "objects/Platform.hpp"
#include "objects/Player.hpp"
#include <cmath>
#ifdef _DEBUG
#include <iostream>
#endif

Platform::Platform(double x, double y, double width)
    : PlaneEntity(x, y, width) {}

Platform Platform::dummyPlatform() { return Platform(0, 0, 0); }

void Platform::specializeConvexShape(sf::ConvexShape &shape) {
  shape.setOutlineColor(sf::Color(220, 220, 220));
}