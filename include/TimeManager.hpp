#ifndef _TIME_MANAGER_HPP_
#define _TIME_MANAGER_HPP_

#include <chrono>

class TimeManager;

/**
 * An opaque time point used to measure durations
 * without disclosing the actual representation of the time.
 */
class TimePoint {
  friend class TimeManager;

private:
  friend double operator-(const TimePoint &lhs, const TimePoint &rhs);
  TimeManager *m_parent;
  std::chrono::system_clock::time_point m_time;
  TimePoint(TimeManager *parent,
            const std::chrono::system_clock::time_point &time);

public:
  /**
   * Create an unitialized time point.
   * This method allows to declare variables of type TimePoint
   * while deferring their initialization.
   * The unitialized time point should not be used.
   */
  TimePoint();
  /**
   * Return the integral number of seconds elapsed between the current time
   * point and the clock's epoch (typically Thu Jan 1 00:00:00 1970).
   */
  unsigned int time_since_epoch() const;
};

/**
 * This class provides a method to get a TimePoint corresponding to
 * the current system point.
 * It encapsulates the manipulation of the built-in C++ time API.
 *
 */
class TimeManager {

  friend class TimePoint;

private:
  double m_scale;

public:
  /**
   * Construct a new Time Manager object
   * @param speed The virtual speed of the time.
   * A consumer using this object will be under the
   * impression that the time goes 'speed' times as fast as the real clock's
   * time. A value of 1.0 corresponds to a normal speed.
   */
  TimeManager(double speed = 1.0);
  /**
   * Return the current time.
   */
  const TimePoint getCurrentTime();
  friend double operator-(const TimePoint &lhs, const TimePoint &rhs);
};

#endif