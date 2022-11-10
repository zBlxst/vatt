#ifndef _GAME_MENU_HPP_
#define _GAME_MENU_HPP_

#include "menu/ContinueGameMenuItem.hpp"
#include "menu/IMenu.hpp"
#include "menu/NewGameMenuItem.hpp"
#include "menu/QuitMenuItem.hpp"

class GameMenu : public IMenu {

public:
  GameMenu(GameManager &game, const sf::Font &font);
};

#endif