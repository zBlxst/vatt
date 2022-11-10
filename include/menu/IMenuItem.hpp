#ifndef _IMENU_ITEM_HPP_
#define _IMENU_ITEM_HPP_

#include "Component.hpp"
#include <SFML/Graphics.hpp>
#include <string>

class GameManager;

class IMenuItem : public Component {

private:
  class ItemText : sf::Text {
    friend class IMenuItem;

  private:
    ItemText(const std::string &text);
  };

  bool m_selected;
  ItemText m_text;
  sf::Color m_color = sf::Color::White;
  sf::Color m_selected_color = sf::Color::Yellow;
  sf::Color m_inactive_color = sf::Color(150, 150, 150);

protected:
  GameManager &m_game;
  IMenuItem(GameManager &game, const std::string &text);
  IMenuItem(GameManager &game, const std::string &text, const sf::Font &font);

  virtual bool onClick();

public:
  void setFont(const sf::Font &font);
  const sf::Font *getFont() const;
  void setText(const std::string &text);
  const std::string getText() const;

  void draw(sf::RenderWindow &window, const sf::FloatRect &clipRect);
  const sf::Vector2f getSize() const;

  void selected();
  void unselected();
  bool raiseOnClick();
  virtual void reset();
  virtual void setActive(bool active) override;
};

#endif