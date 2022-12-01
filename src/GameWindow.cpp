// -*- lsst-c++ -*-

#include "GameWindow.hpp"
#include <stdexcept>
#include <unistd.h>

GameWindow::GameWindow() {

  sf::ContextSettings settings;
  settings.antialiasingLevel = 8.0;

  sf::VideoMode screen = sf::VideoMode::getDesktopMode();
  sf::VideoMode windowSize(screen.width * 0.9, screen.height * 0.9);

  setFramerateLimit(60);

  create(windowSize, "VATT", sf::Style::Close, settings);

  sf::Vector2i position(screen.width * 0.05, screen.height * 0.05);
  setPosition(position);
}
