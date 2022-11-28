// -*- lsst-c++ -*-

#ifndef _COLLECTIBLE_HPP_
#define _COLLECTIBLE_HPP_

#include "RectangleEntity.hpp"

class Collectible : public RectangleEntity {

protected:
  sf::Sprite m_sprite;

public:
  Collectible(const filesystem_path &path, double x, double y, double width,
              double height);
  bool collected = false;
};

#endif