// -*- lsst-c++ -*-

#include "Coin.hpp"

sf::Texture Coin::coin_texture;

Coin::Coin(double x, double y)
    : Collectible("assets/coin.png", x, y, Coin::COIN_HEIGHT,
                  Coin::COIN_WIDTH) {}
