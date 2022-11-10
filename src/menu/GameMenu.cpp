#include "menu/GameMenu.hpp"

GameMenu::GameMenu(GameManager &manager, const sf::Font &font) {

  addItem(std::make_shared<ContinueGameMenuItem>(manager, font));
  addItem(std::make_shared<NewGameMenuItem>(manager, font));
  addItem(std::make_shared<QuitMenuItem>(manager, font));

  reset();
}
