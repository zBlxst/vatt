#ifndef _GAME_OBJECT_HPP_
#define _GAME_OBJECT_HPP_

#include <Component.hpp>
#include <Transform.hpp>
#include <memory>
#include <vector>

class GameObject {

public:
  Transform m_transform;
  const std::vector<std::shared_ptr<Component>> getComponentList() const;
  const typename std::vector<std::shared_ptr<Component>>::size_type
  getComponentCount() const;
  void addComponent(std::shared_ptr<Component> new_component);

private:
  std::vector<std::shared_ptr<Component>> m_components;
};

#endif