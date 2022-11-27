// -*- lsst-c++ -*-

#ifndef _PLATFORM_GENERATOR_HPP_
#define _PLATFORM_GENERATOR_HPP_

#include "Platform.hpp"
#include "calc/PolynomCalc.hpp"
#include "calc/Quantity.hpp"
#include <thread>

/**
 * This class provides methods to generate new
 * platforms sequentially, while ensuring that the
 * player can always go from a platform to the next one.
 *
 * @see Read platform_generation.pdf
 * for explanation of the method and the physics of the game.
 */
class PlatformGenerator {

#ifdef _TEST
public:
#else
private:
#endif
  /// The maximum Y (minimum height) of the player.
  static const Length PLAYER_MAX_Y;
  /// The minimum Y (maximum height) of the player.
  static const Length PLAYER_MIN_Y;
  /// The initial vertical speed of the jump.
  static const Speed V_JMP;

  /// The value of the gravity acceleration.
  static const Acceleration g;
  /// The initial acceleration due to gliding.
  /// @see platform_generation.pdf
  static const Acceleration G_0;
  /// The maximum gliding time.
  static const Time T_max;

  /**
   * The polynomial corresponding to the evolution of the
   * trajectory of the jump (i.e. player_Y(t) - y_0) before the player stops
   * gliding. It is necessary to add y_0 (the initial Y position of the player)
   * to get the actual trajectory.
   * It is sensible to evaluate this polynomial only with t between
   * 0 and the player's gliding time.
   */
  static const Polynomial3<0, 1, 1, 0> Y_BEFORE_GLIDING_ENDS;
  /**
   * Return the polynomial corresponding to the trajectory of the jump
   * (i.e. Y(t)) after the player stopped gliding, assuming they have glided for
   * t_0 < T_max. It is sensible to evaluate this polynomial only with t >= t_0.
   *
   * @param t_0 The gliding time
   * @param y_0 The initial Y position of the player (before the beginning of
   * the jump)
   */
  static const Polynomial2<0, 1, 1, 0> getYAfterGlidingEnds(const Time &t_0,
                                                            const Length &y_0);

  /**
   * Get the Y position of a jumping player at time t, depending on the gliding
   * time t_0 and the initial Y position of the player, y_0.
   *
   * @param t The time elapsed since the beginning of the jump
   * @param t_0 The gliding time of the player
   * @param y_0 The initial Y position of the player (before the beginning of
   * the jump)
   */
  static const Length getY(const Time &t, const Time &t_0, const Length &y_0);

  static const Time computeT_1();
  /**
   * T_1 is the minimum gliding time that allows to reach the maximum height of
   * a jump. If T_1 < T_max, gliding for more than T_1 may allow the player to
   * go further, but not higher.
   * @see platform_generation.pdf
   */
  static const Time T_1;

  /**
   *  Get the critical time of the jump, assuming the player glides for t_0.
   * The critical time is the time when the vertical speed is null and
   * Player::getY() is minimum.
   */
  static const Time getCriticalTime(const Time &t_0);
  /**
   * The polynomial that gives the height of a jump as a function of the gliding
   * time. The gliding time used to evaluate the polynomial must be no greater
   * than T_1, otherwise the result is unspecified.
   */
  static const Polynomial4<0, 1, 1, 0> JUMP_HEIGHT;

  /// The height of the smallest jump (without gliding)
  static const Length H_MIN;
  /// The height of the highest jump (when gliding for T_1)
  static const Length H_MAX;

  /**
   * Get the duration of a free fall between heights y_0 (origin) and y
   * (destination), assuming no initial vertical speed.
   */
  static const Time getFallTime(const Length &y_0, const Length &y);
  /**
   * Get the minimum time after which a jumping player may expect to reach
   * the height y after jumping from a platform at height y_0.
   *
   * @see platform_generation.pdf
   */
  static const Time getMinJumpLandingTime(const Length &y_0, const Length &y);
  /**
   * Get the maximum time after which a jumping player may expect to reach
   * the height y after jumping from a platform at height y_0.
   *
   * @see platform_generation.pdf
   */
  static const Time getMaxJumpLandingTime(const Length &y_0, const Length &y);
  /**
   * Get the time the player is expected to glide for to jump from a platform at
   * height y_0 to a platform at height y in T_p seconds.
   */
  static const Time getExpectedGlidingTime(const Time &T_p, const Length &y_0,
                                           const Length &y);

  /**
   * Fix possible collisions with the side of the platforms due to the
   * player's being approximatively considered as a single material point in the
   * physical model.
   *
   * @return (T_p', Y_p') where Y_p' = y(T_p')
   */
  static const std::tuple<Time, Length>
  fixCollisions(const Speed &v_x, const Length &y_0, const Length &y,
                const Time &T_p, const Time &t_0);

private:
  GameManager &m_board;
  std::thread m_generator;
  bool m_generating = false;
  /**
   * Take a random landing time for a player that goes from a platform at height
   * y_0 to a platform at height y. The randomness is provided by the
   * GameManager.
   *
   * @param should_jump Indicates whether the player is expected to jump.
   */
  const Time takeRandomLandingTime(const bool should_jump, const Length &y_0,
                                   const Length &y);

  /**
   * Return a pseudo-random quantity between min and max, with physical
   * dimension Length^L * Time^T, using the GameManager's random generator.
   */
  template <int L, int T>
  Quantity<L, T> randQuantity(const Quantity<L, T> &min,
                              const Quantity<L, T> &max);

  /**
   * Base method to generate platforms, responsible for calling all the
   * auxiliary methods. The generated platforms are not returned, they are
   * directly added to the GameManager instead. This method should loop until
   * the generation is stopped.
   *
   * Some additional comments are provided in the implementation.
   * @see platform_generation.pdf
   */
  void generatePlatform();

public:
  PlatformGenerator(GameManager &board) : m_board(board){};
  /**
   * Start the generation of new platforms.
   * The generation will continue until stopGeneration is called.
   * If the generation is already started, this method has no effect.
   *
   * The generation MUST be stopped before the PlatformGenerator is destroyed.
   */
  void startGeneration() noexcept;
  /**
   * Stop the generation of new platforms.
   * If the generation has not been started or is already stopped, this method
   * has no effect.
   * This method blocks until the generation is effectively stopped.
   */
  void stopGeneration() noexcept;
};

#endif