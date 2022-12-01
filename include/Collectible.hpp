// -*- lsst-c++ -*-

#ifndef _COLLECTIBLE_HPP_
#define _COLLECTIBLE_HPP_

#include "objects/CircleEntity.hpp"

/**
 * An entity that can be collected by the user. *
 */
class Collectible {

private:
  bool m_collected = false;

public:
  Collectible();
  /// Whether the entity has been collected.

  bool isCollected() const;
  void markCollected();
};

#endif
