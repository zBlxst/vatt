#include "TimeManager.hpp"
#include <chrono>
#include <stdexcept>

TimePoint::TimePoint(TimeManager *parent,
                     const std::chrono::system_clock::time_point &time)
    : m_parent(parent), m_time(time) {}

TimePoint::TimePoint() : m_parent(NULL) {}

void throw_uninitialized() {
  throw std::logic_error(
      "TimePoint: Illegal usage attempt of an uninitialized time point");
}

unsigned int TimePoint::time_since_epoch() const {
  if (m_parent == NULL) {
    throw_uninitialized();
  }
  auto tse = m_time.time_since_epoch();
  return (unsigned int)std::chrono::duration_cast<std::chrono::seconds>(tse)
      .count();
}

TimeManager::TimeManager(double speed) : m_scale(speed) {
  if (speed <= 0) {
    throw std::logic_error("TimeManager: Speed must be strictly positive.");
  }
}

const TimePoint TimeManager::getCurrentTime() {
  return TimePoint(this, std::chrono::system_clock::now());
}

/**
 * Return the elapsed time between the two TimePoints
 * (in seconds, double precision).
 * The time points must have been initialized by the same
 * TimeManager instance.
 * The returned value already takes into account the speed of the TimeManager.
 */
double operator-(const TimePoint &lhs, const TimePoint &rhs) {
  if (lhs.m_parent == NULL || rhs.m_parent == NULL) {
    throw_uninitialized();
  }
  if (lhs.m_parent != rhs.m_parent) {
    throw std::logic_error("Incomparables time points");
  }
  const std::chrono::duration<double> duration = lhs.m_time - rhs.m_time;
  return lhs.m_parent->m_scale * duration.count();
}
