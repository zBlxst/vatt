// -*- lsst-c++ -*-

#include "Platform.hpp"
#include "Player.hpp"
#include <cmath>
#ifdef _DEBUG
#include <iostream>
#endif

Platform::Platform(double x, double y, double width)
    : PlaneEntity(x, y, width) {}

Platform Platform::dummyPlatform() { return Platform(0, 0, 0); }
