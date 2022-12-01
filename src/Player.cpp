// -*- lsst-c++ -*-

#include "Player.hpp"

Player::Player(double x, double y, double width, double height,
               GameManager &board,
               std::vector<std::filesystem::path> &texture_paths)
    : RectangleEntity(texture_paths, x, y, width, height),
      m_base_height(height), m_speed_y(0), m_board(board) {}

void Player::startJump() noexcept {
  if (m_rolling) {
    return;
  }

  if (m_board.isOnAPlatform(*this, NULL)) {
    m_gliding = BASE_GLIDE_POWER;
    m_speed_y = -BASE_JUMP_SPEED;
  }
  // Cannot jump if the player is not on the ground.
}

void Player::stopJump() noexcept { m_gliding = 0; }

void Player::fall(double new_y) {

  Platform platform = Platform::dummyPlatform();

  if (m_board.isOnAPlatform(*this, &platform) && m_speed_y > 0) {
    if (m_rolling && !m_bent_down) {
      setHeight(m_base_height / 2);
      putJustAbove(platform);
      m_bent_down = true;
    } else if (!m_rolling && m_bent_down) {
      setHeight(m_base_height);
      putJustAbove(platform);
      m_bent_down = false;
    }
    m_speed_y = 0;

    return;
  }

  std::vector<std::filesystem::path> player_textures;
  player_textures.push_back("assets/player.png");
  Player test(getX(), new_y, getWidth(), getHeight(), m_board, player_textures);

  if (m_board.isCollidingPlatform(test, &platform)) {
    if (platform.getY() <= getY()) {
      // Below the platform, cannot go through it.
      test.putJustBelow(platform);
    } else if (platform.getY() >= getY()) {
      // The player is on a platform again
      test.putJustAbove(platform);
    }
    stopJump();
    m_speed_y = 0;
  }

  setY(test.getY());
}

bool Player::tick(double elapsed) {

  double acceleration = GameManager::GRAVITY_ACCELERATION;

  if (m_gliding > 0) {
    acceleration -= m_gliding;
    m_gliding -= BASE_GLIDE_POWER * elapsed / MAX_GLIDE_DURATION;
  }
  m_speed_y += acceleration * elapsed;

  fall(getY() + m_speed_y * elapsed);

  return getY() <= GameManager::TOTAL_VERTICAL_DIV;
}

void Player::startRoll() {
  if (m_gliding > 0) {
    return;
  }
  m_rolling = true;
}

void Player::stopRoll() { m_rolling = false; }

void Player::collect(Coin &coin) {
  m_board.getSession().addCoin(1);
  coin.collected = true;
}

int Player::getPlayerId() const { return m_player_id; }
