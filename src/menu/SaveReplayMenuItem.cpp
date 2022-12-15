#include "menu/SaveReplayMenuItem.hpp"
#include "GameManager.hpp"

SaveReplayMenuItem::SaveReplayMenuItem(GameManager &game, const sf::Font &font)
    : IMenuItem(game, "SAVE REPLAY", font) {}

void SaveReplayMenuItem::reset() {
  IMenuItem::reset();
  setActive(!m_game.isAlive() && m_game.getScore() > 0 &&
            !m_game.isInReplayMode());
}

bool SaveReplayMenuItem::onClick() {
  m_game.saveReplay();
  m_game.resetGame();
  reset();
  return true;
}