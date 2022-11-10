// -*- lsst-c++ -*-

#include "Player.hpp"

Player::Player(double x, double y, double width, double height)
    : RectangleEntity("assets/player.png", x, y, width, height),
      m_base_height(height), m_speed_y(0) {}

void Player::startJump(GameManager &board) noexcept {
  if (m_rolling) {
    return;
  }

  if (board.isOnAPlatform(*this, NULL)) {
    m_gliding = BASE_GLIDE_POWER;
    m_speed_y = -BASE_JUMP_SPEED;
  }
  // Cannot jump if the player is not on the ground.
}

void Player::stopJump(GameManager &board) noexcept { m_gliding = 0; }

/**
 * @brief Tries to move the player vertically to new_y, unless a platform
 * hinders the move.
 *
 * @param new_y The vertical coordinate the player must move to.
 * Should be computed with m_speed_y
 */
void Player::fall(GameManager &board, double new_y) {

  Platform platform = Platform::dummyPlatform();

  if (board.isOnAPlatform(*this, &platform) && m_speed_y > 0) {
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
    m_fall_rolling = false;

    return;
  }

  m_fall_rolling = m_fall_rolling || m_rolling;

  Player test(getX(), new_y, getWidth(), getHeight());

  if (board.isCollidingPlatform(test, &platform)) {
    if (platform.getY() <= getY()) {
      // Below the platform, cannot go through it.
      test.putJustBelow(platform);
    } else if (platform.getY() >= getY()) {
      // The player is on a platform again
      test.putJustAbove(platform);
    }
    stopJump(board);
    m_speed_y = 0;
  }

  setY(test.getY());
}

bool Player::tick(GameManager &board, double elapsed) {

  double acceleration = GameManager::GRAVITY_ACCELERATION;

  if (m_gliding > 0) {
    acceleration -= m_gliding;
    m_gliding -= BASE_GLIDE_POWER * elapsed / MAX_GLIDE_DURATION;
  }
  /*  TODO
      if(m_rolling && !m_fall_rolling){
          m_fall_rolling = true;
          m_speed_y += ROLL_FALL_SPEED;
      }
  */
  m_speed_y += acceleration * elapsed;

  fall(board, getY() + m_speed_y * elapsed);

  return getY() <= GameManager::TOTAL_VERTICAL_DIV;
}

void Player::startRoll(GameManager &board) {
  if (m_gliding > 0) {
    return;
  }
  m_rolling = true;
}

void Player::stopRoll(GameManager &board) { m_rolling = false; }

int Player::getPlayerId() const { return m_player_id; }
