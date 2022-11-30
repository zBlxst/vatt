// -*- lsst-c++ -*-

#include "generators/CoinGenerator.hpp"
#include "GameManager.hpp"

CoinGenerator::CoinGenerator(GameManager &gameManager) : m_board(gameManager) {}

void CoinGenerator::generateCoin() {

  const Platform &platform = m_board.getLastPlatform();
  double left = platform.getX();
  double right = platform.getRight();
  double y = platform.getY();

  if (m_board.randDouble(0, 1) < 0.4) {
    Coin newCoin(m_board.randDouble(left + Coin::COIN_SPAWN_HEIGHT,
                                    right - Coin::COIN_SPAWN_HEIGHT),
                 y - Coin::COIN_SPAWN_HEIGHT - Coin::COIN_RADIUS);
    m_board.addCoin(newCoin);
  }
}