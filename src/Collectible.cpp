// -*- lsst-c++ -*-

#include "Collectible.hpp"

Collectible::Collectible(const filesystem_path &texture_path, double x,
                         double y, double width, double height)
    : RectangleEntity(texture_path, x, y, width, height), collected(false) {}
