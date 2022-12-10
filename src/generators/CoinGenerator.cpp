// -*- lsst-c++ -*-

#include "generators/CoinGenerator.hpp"
#include "GameManager.hpp"

CoinGenerator::CoinGenerator(GameManager &gameManager) : m_board(gameManager) {}

// Example to generate coins on the trajectory of the player.
// (Warning: this can help the player to determine when they should
// press and release the 'Space' key...)

// TODO: remove those comments and the deprecated functions below

// Remember: trajectory.getX() gives the position of the left of the player
// (same as Player.getX()),
// and trajectory.getY() the position of the bottom of the player
// (whereas Player.getY() gives the position of the top of the player).

// Note: the provided trajectory is that used to generate the platforms.
// It uses a "jump late, land early" strategy.
// You can use the class JumpTrajectory to determine another valid trajectory
// and generate coins on it (see in particular the static methods
// JumpTrajectory::getMinJumpLandingTime, JumpTrajectory::getMaxJumpLandingTime
// and JumpTrajectory::getExpectedGlidingTime).

// Generate a coin every 0.2 seconds:
[[deprecated]] void __generate_example_1(GameManager &m_board) {

  const JumpTrajectory &trajectory = m_board.getLastJumpTrajectory();
  for (Time i = Time(0); i < trajectory.getExpectedLandingTime();
       i = i + Time(0.2)) {

    const double x =
        m_board.getLocalX(trajectory.getX(m_board.getGameSpeedModel(), i)) +
        GameManager::PLAYER_WIDTH / 2;
    const double y =
        trajectory.getY(i).requireRealValue() - GameManager::PLAYER_HEIGHT / 2;

    Coin newCoin(x, y);
    m_board.addCoin(newCoin);
  }
}

// Generate a coin every 50 horizontal divisions:
[[deprecated]] void __generate_example_2(GameManager &m_board) {
  const JumpTrajectory &trajectory = m_board.getLastJumpTrajectory();
  const ISpeedModel &model = m_board.getGameSpeedModel();

  const Length x_0 = trajectory.getInitialX();
  const Length X_p =
      trajectory.getX(model, trajectory.getExpectedLandingTime());

  for (Length i = x_0; i <= X_p; i = i + Length(50)) {
    Time t = model.getTime(i) - trajectory.getBeginningOfEvent();

    const double x = m_board.getLocalX(i) + GameManager::PLAYER_WIDTH / 2;
    const double y =
        trajectory.getY(t).requireRealValue() - GameManager::PLAYER_HEIGHT / 2;

    Coin newCoin(x, y);
    m_board.addCoin(newCoin);
  }
}

// Generate a coin at a random point of the trajectory
[[deprecated]] void __generate_example_3(GameManager &m_board) {
  const JumpTrajectory &trajectory = m_board.getLastJumpTrajectory();

  const Time T_p = trajectory.getExpectedLandingTime();
  const double t_coin = m_board.randDouble(0, T_p.requireRealValue());

  const double x = m_board.getLocalX(
      Length(trajectory.getX(m_board.getGameSpeedModel(), t_coin)));
  const double y = trajectory.getY(t_coin);

  Coin newCoin(x + GameManager::PLAYER_WIDTH / 2,
               y - GameManager::PLAYER_HEIGHT / 2);
  m_board.addCoin(newCoin);
}

void CoinGenerator::generateCoin() {
  __generate_example_3(m_board);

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