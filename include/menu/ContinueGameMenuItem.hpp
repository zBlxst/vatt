#ifndef _CONTINUE_GAME_ITEM_HPP_
#define _CONTINUE_GAME_ITEM_HPP_

#include "menu/IMenuItem.hpp"

class ContinueGameMenuItem : public IMenuItem {

protected:
  virtual bool onClick() override;

public:
  ContinueGameMenuItem(GameManager &game, const sf::Font &font);
  virtual void reset() override;
};

#endif