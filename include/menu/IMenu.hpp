#ifndef _IMENU_HPP_
#define _IMENU_HPP_

#include "GameObject.hpp"
#include "IMenuItem.hpp"

class IMenu : GameObject {

  typedef std::vector<std::shared_ptr<Component>>::size_type size_type;

private:
  int m_selected_index = 0;
  void setSelection(size_type selection);
  void incrSelection();
  void decrSelection();

protected:
  void addItem(const std::shared_ptr<IMenuItem> &item);
  IMenuItem *getItem(size_type index) const;

  IMenu();

public:
  void draw(sf::RenderWindow &window);
  void reset();
  void notifyKeyPressed(const sf::Keyboard::Key &key);
};

#endif