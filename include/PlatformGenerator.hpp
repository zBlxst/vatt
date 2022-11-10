// -*- lsst-c++ -*-

#ifndef _PLATFORM_GENERATOR_HPP_
#define _PLATFORM_GENERATOR_HPP_

#include "Platform.hpp"
#include "calc/PolynomCalc.hpp"
#include "calc/Quantity.hpp"
#include <thread>

class PlatformGenerator {

#ifdef _TEST
public:
#else
private:
#endif
  static const Length PLAYER_MAX_Y;
  static const Length PLAYER_MIN_Y;
  static const Speed V_JMP;

  static const Acceleration g;
  static const Acceleration G_0;
  static const Time T_max;

  static const Polynomial3<0, 1, 1, 0> Y_BEFORE_GLIDING_ENDS;
  static const Polynomial2<0, 1, 1, 0> getYAfterGlidingEnds(const Time &t_0,
                                                            const Length &y_0);
  static const Length getY(const Time &t, const Time &t_0, const Length &y_0);

  static const Time computeT_1();
  static const Time T_1;

  static const Time getCriticalTime(const Time &t_0);
  static const Polynomial4<0, 1, 1, 0> JUMP_HEIGHT;

  static const Length H_MIN;
  static const Length H_MAX;

  static const Time getFallTime(const Length &y_0, const Length &y);
  static const Time getMinJumpLandingTime(const Length &y_0, const Length &y);
  static const Time getMaxJumpLandingTime(const Length &y_0, const Length &y);
  static const Time getExpectedGlidingTime(const Time &T_p, const Length &y_0,
                                           const Length &y);
  static const std::tuple<Time, Length>
  fixCollisions(const Speed &v_x, const Length &y_0, const Length &y,
                const Time &T_p, const Time &t_0);

private:
  GameManager &m_board;
  std::thread m_generator;
  bool m_generating = false;
  const Time takeRandomLandingTime(const bool should_jump, const Length &y_0,
                                   const Length &y);

  template <int L, int T>
  Quantity<L, T> randQuantity(const Quantity<L, T> &min,
                              const Quantity<L, T> &max);
  void generatePlatform();

public:
  PlatformGenerator(GameManager &board) : m_board(board){};
  void startGeneration() noexcept;
  void stopGeneration() noexcept;
};

#endif