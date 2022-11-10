#ifndef _NEW_GAME_ITEM_HPP_
#define _NEW_GAME_ITEM_HPP_

#include "menu/IMenuItem.hpp"

class NewGameMenuItem : public IMenuItem {

protected:
  virtual bool onClick() override;

public:
  NewGameMenuItem(GameManager &game, const sf::Font &font);
};

#endif