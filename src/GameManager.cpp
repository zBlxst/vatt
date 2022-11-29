// -*- lsst-c++ -*-

#define _PLAT_GEN_NO_ENFORCEMENT false
#if _PLAT_GEN_NO_ENFORCEMENT
#warning "Platform generation is not enforced (probable bug)"
#endif

#include "GameManager.hpp"
#include "PlatformGenerator.hpp"
#include <cmath>
#ifdef _DEBUG
#include <iostream>
#endif
#include <stdexcept>
#include <time.h>

sf::Font GameManager::font;

void GameManager::loadAssets() {
  GameManager::font.loadFromFile("assets/arial.ttf");
}

GameManager::GameState::GameState(GameManager &manager,
                                  unsigned int seed /* = 0 */,
                                  unsigned int num_players /*= 1*/) {

  if (num_players == 0) {
    throw std::logic_error("GameManager: There must be at least one player");
  }
  if (num_players != 1) {
    throw std::logic_error("GameManager: Multiplayer not yet implemented");
  }

  if (seed == 0) {
    seed = manager.getTimeManager().getCurrentTime().time_since_epoch();
    m_random_generator.seed(seed);
  }
  m_seed = seed;

  const int width = GameManager::TOTAL_HORIZONTAL_DIV;
  const int height = GameManager::TOTAL_VERTICAL_DIV;

  const double player_x = width / 20.0;
  const double player_y = 0;

  for (unsigned int i = 0; i < num_players; i++) {
    m_players.push_back(
        Player(player_x, player_y, PLAYER_WIDTH, PLAYER_HEIGHT, manager));
  }

  // Start with an initial platform
  Platform plat(0, height * 0.9, width / 3.0);
  m_players[0].putJustAbove(plat);
  m_platforms.push_back(plat);
}

GameManager::GameManager(Session &session, unsigned int seed /* = 0 */,
                         unsigned int num_players /*= 1*/)
    : m_session(session), m_state(*this, seed, num_players),
      m_menu(GameMenu(*this, font)), m_platform_generator(*this) {
  initGame();
}

GameManager::~GameManager() {
  if (isAlive()) {
    stopGame();
  }
  if (m_state.m_looper.joinable()) {
    m_state.m_looper.join();
  }
  m_platform_generator.stopGeneration();
  m_session.save();
}

double GameManager::getGameSpeed() const {
#ifdef _TEST
  if (!m_state.m_player_running) {
    return 0;
  }
#endif
  // Initially 10 seconds for the right-most point of the screen to disappear on
  // the left.
  return (1 + log(getScore() / 50 + 1)) * TOTAL_HORIZONTAL_DIV / 10.0;
}

double GameManager::getScore() const { return m_state.m_score; }

bool GameManager::isOnAPlatform(const Player &player,
                                Platform *ret_platform) const {
  for (const Platform &platform : m_state.m_platforms) {
    if (platform.getX() <= player.getRight() &&
        platform.getRight() >= player.getX() && player.isJustAbove(platform)) {
      if (ret_platform != NULL) {
        *ret_platform = platform;
      }
      return true;
    }
  }
  return false;
}

bool GameManager::isCollidingPlatform(const Player &player,
                                      Platform *ret_platform) const {
  for (const Platform &platform : m_state.m_platforms) {
    if (platform.isColliding(player)) {
      if (ret_platform != NULL) {
        *ret_platform = platform;
      }
      return true;
    }
  }
  return false;
}

bool GameManager::tick(double elapsed) {
  double speed = elapsed * getGameSpeed();

  bool alive = true;

  m_plat_mutex.lock();
  for (Platform &platform : m_state.m_platforms) {
    platform.move(-speed, 0);

    for (Player &player : m_state.m_players) {
      if (platform.isColliding(player)) {
#if _DEBUG
        std::cout << "Player " << player
                  << " died after a collision with: " << platform << std::endl;
#endif
        alive = false;
      }
    }
  }

  for (Coin &coin : m_state.m_coins) {
    coin.move(-speed, 0);

    for (Player &player : m_state.m_players) {
      if (coin.isColliding(player) && !coin.collected) {
        player.collect(coin);
      }
    }
  }

  m_state.m_platforms.erase(
      std::remove_if(m_state.m_platforms.begin(), m_state.m_platforms.end(),
                     [](Platform &platform) {
                       return platform.getRight() <
                              -GameManager::TOTAL_HORIZONTAL_DIV;
                     }),
      m_state.m_platforms.end());

  m_state.m_coins.erase(
      std::remove_if(m_state.m_coins.begin(), m_state.m_coins.end(),
                     [](Coin &coin) {
                       return coin.getRight() <
                                  -GameManager::TOTAL_HORIZONTAL_DIV ||
                              coin.collected;
                     }),
      m_state.m_coins.end());

  m_plat_mutex.unlock();

  if (!alive) {
    return false;
  }

  for (Player &player : m_state.m_players) {
    alive = player.tick(elapsed) && alive;
  }

  m_state.m_score += elapsed;

  return alive;
}

Player &GameManager::getPlayer(int id) { return m_state.m_players[id]; }

Session &GameManager::getSession() { return m_session; }

const Platform &GameManager::getLastPlatform() {
  m_plat_mutex.lock();
  const Platform &plat = m_state.m_platforms.back();
  m_plat_mutex.unlock();
  return plat;
}

#ifdef _TEST
void GameManager::addPlatform(Platform &newPlatform, bool should_jump,
                              double t_0, double T_p) {
#else
void GameManager::addPlatform(Platform &newPlatform) {
#endif
  m_plat_mutex.lock();
#ifdef _TEST
  Platform &plat = m_state.m_platforms.back();
  plat._test_should_jump = should_jump;
  plat._test_exp_gliding_time = t_0;
  plat._test_exp_landing_time = T_p;
  newPlatform._test_id = plat._test_id + 1;
#endif
  m_state.m_platforms.push_back(newPlatform);
  m_plat_mutex.unlock();
}
void GameManager::addCoin(Coin &coin) {
  m_plat_mutex.lock();
  m_state.m_coins.push_back(coin);
  m_plat_mutex.unlock();
}

void GameManager::drawAlive(sf::RenderWindow &window) {

  m_plat_mutex.lock();
  for (Platform &platform : m_state.m_platforms) {
    window.draw(platform.getConvexShape(window));
  }

  for (Player &player : m_state.m_players) {
    window.draw(player.getSprite(window));
  }

  for (Coin &coin : m_state.m_coins) {
    if (!coin.collected) {
      window.draw(coin.getCircleShape(window));
    }
  }

  m_plat_mutex.unlock();

  sf::Text text;
  text.setFont(GameManager::font);
  text.setString("Score: " + std::to_string((int)getScore()));
  text.setFillColor(sf::Color::White);
  text.setPosition({20, 20});
  text.setCharacterSize(24);
  text.setStyle(sf::Text::Bold);
  window.draw(text);

  text.setFont(GameManager::font);
  text.setString("Best Score: " +
                 std::to_string((int)getSession().getBestScore()));
  text.setFillColor(sf::Color::White);
  text.setPosition({20, 44});
  text.setCharacterSize(24);
  text.setStyle(sf::Text::Bold);
  window.draw(text);

  text.setFont(GameManager::font);
  text.setString("Coins: " + std::to_string((int)getSession().getCoins()));
  text.setFillColor(sf::Color::White);
  text.setPosition({20, 68});
  text.setCharacterSize(24);
  text.setStyle(sf::Text::Bold);
  window.draw(text);
}
void GameManager::drawMenu(sf::RenderWindow &window) { m_menu.draw(window); }
void GameManager::draw(sf::RenderWindow &window) {

  window.clear(sf::Color(20, 20, 60, 255));

  if (isAlive() && m_state.m_running) {
    drawAlive(window);
  } else {
    drawMenu(window);
  }
}

double GameManager::randDouble(double min, double max) {
  if (min == max) {
    return min;
  }
  if (min > max) {
    throw std::logic_error(
        "GameManager::randDouble: Min must be lower than max.");
  }

  return m_state.m_real_distrib(
      m_state.m_random_generator,
      std::uniform_real_distribution<>::param_type(min, max));
}

bool GameManager::needsNewPlatform() const {
  return m_state.m_platforms.back().getX() <=
         2 * GameManager::TOTAL_HORIZONTAL_DIV;
}

bool GameManager::needsPlatformCritical() const {
#if _PLAT_GEN_NO_ENFORCEMENT
  return false;
#endif
  return m_state.m_platforms.back().getRight() <=
         GameManager::TOTAL_HORIZONTAL_DIV;
}

void GameManager::game_loop() {
  TimePoint last_tick = m_time_manager.getCurrentTime();
  while (isAlive()) {
    TimePoint cur_time = m_time_manager.getCurrentTime();
    double elapsed = cur_time - last_tick;
    if (!tick(elapsed)) {
#ifdef _DEBUG
      std::cout << "Lost the game" << std::endl;
#endif
      m_state.m_alive = false;
    }

    if (isAlive() && !m_state.m_running) {
      while (isAlive() && !m_state.m_running)
        ;
      last_tick = m_time_manager.getCurrentTime();
    } else {
      last_tick = cur_time;
    }

    while (isAlive() && needsPlatformCritical())
#ifdef _DEBUG
    {
      std::cout << "Unexpectedly waiting for platforms to be generated!"
                << std::endl;
    }
#else
      ;
#endif
  }
  m_menu.reset();
  onGameStop();
}

void GameManager::onGameStop() {
  m_platform_generator.stopGeneration();
  for (OnGameOverListener &listener : m_game_over_listeners) {
    listener(*this);
  }
}
void GameManager::onGameQuit() {
  for (OnGameQuitListener &listener : m_game_quit_listeners) {
    listener(*this);
  }
}

void GameManager::startGame() {

  if (isAlive()) {
    return;
  }
  if (m_state.m_looper.joinable()) {
    throw std::logic_error("GameManager::startGame: Game already started");
  }

  m_state.m_alive = true;
  m_state.m_running = true;

  m_state.m_looper = std::thread([this]() { this->game_loop(); });
}

void GameManager::stopGame() noexcept {
  m_state.m_alive = false;
  m_session.updateBestScore(getScore());

  m_menu.reset();
  if (m_state.m_looper.joinable()) {
    m_state.m_looper.join();
  }
}

void GameManager::pauseGame() noexcept {
  m_state.m_running = false;
  getPlayer(0).stopRoll();
  m_menu.reset();
}
void GameManager::resumeGame() noexcept { m_state.m_running = true; }
void GameManager::pauseOrResumeGame() noexcept {
  if (m_state.m_running) {
    pauseGame();
  } else {
    resumeGame();
  }
}

bool GameManager::isAlive() { return m_state.m_alive; }

void GameManager::notifyKeyPressed(const sf::Keyboard::Key &key) {
  if (key == sf::Keyboard::Escape) {
    pauseOrResumeGame();
    return;
  }
  if (!isAlive() || !m_state.m_running) {
    m_menu.notifyKeyPressed(key);
    return;
  }
  switch (key) {
  case sf::Keyboard::Space:
    getPlayer(0).startJump();
    break;
  case sf::Keyboard::Down:
  case sf::Keyboard::S:
    getPlayer(0).startRoll();
    break;
  default:
    break;
  }
}

void GameManager::notifyKeyReleased(const sf::Keyboard::Key &key) {
  if (isAlive() && m_state.m_running) {
    switch (key) {
    case sf::Keyboard::Space:
      getPlayer(0).stopJump();
      break;
    case sf::Keyboard::Down:
    case sf::Keyboard::S:
      getPlayer(0).stopRoll();
      break;
    default:
      break;
    }
  }
}

void GameManager::notifyEvent(const sf::Event &event) {
  switch (event.type) {
  case sf::Event::KeyPressed:
    notifyKeyPressed(event.key.code);
    break;
  case sf::Event::KeyReleased:
    notifyKeyReleased(event.key.code);
    break;
  default:
    break;
  }
}

TimeManager &GameManager::getTimeManager() { return m_time_manager; }

void GameManager::setTimeManager(const TimeManager &timeManager) {
  m_time_manager = timeManager;
}

void GameManager::addGameQuitListener(const OnGameQuitListener &listener) {
  m_game_quit_listeners.push_back(listener);
}
void GameManager::addGameOverListener(const OnGameOverListener &listener) {
  m_game_over_listeners.push_back(listener);
}

#ifdef _TEST
void GameManager::stopRunning() { m_state.m_player_running = false; }
#endif

void GameManager::initGame() {
  m_platform_generator.startGeneration();
#if !_PLAT_GEN_NO_ENFORCEMENT
  while (needsNewPlatform())
    ;
#endif
}

void GameManager::resetGame(unsigned int seed /*=0*/,
                            unsigned int num_players /*=1*/) {
  stopGame();

  m_state = GameState(*this, seed, num_players);

  initGame();
}
void GameManager::quitGame() noexcept {
  stopGame();
  onGameQuit();
}
