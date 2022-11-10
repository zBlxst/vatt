#ifndef _QUIT_ITEM_HPP_
#define _QUIT_ITEM_HPP_

#include "menu/IMenuItem.hpp"

class QuitMenuItem : public IMenuItem {

protected:
  virtual bool onClick() override;

public:
  QuitMenuItem(GameManager &game, const sf::Font &font);
};

#endif