// -*- lsst-c++ -*-

#ifndef _COIN_GENERATOR_HPP_
#define _COIN_GENERATOR_HPP_

#include "objects/Coin.hpp"

class GameManager;

class CoinGenerator {

private:
  GameManager &m_board;

public:
  CoinGenerator(GameManager &gameManager);

  void generateCoin();
};

#endif