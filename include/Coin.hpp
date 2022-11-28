// -*- lsst-c++ -*-

#ifndef _COIN_HPP_
#define _COIN_HPP_

#include "Collectible.hpp"

class Coin : public Collectible {
private:
public:
  static sf::Texture coin_texture;

  Coin(double x, double y);

  static double constexpr COIN_HEIGHT = 50.0;
  static double constexpr COIN_WIDTH = 50.0;
};

#endif