#include "Player.hpp"

Player::Player(int x, int y, int width, int height) : m_x(x), m_y(y), m_width(width), m_height(height), hb(Hitbox(m_x, m_y, m_width, m_height)) {}
