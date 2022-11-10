#include <Component.hpp>
#include <Transform.hpp>
#include <memory>
#include <vector>

#ifndef _GAMEOBJECT_HPP_
#define _GAMEOBJECT_HPP_

class GameObject {

public:
  Transform m_transform;
  const std::vector<std::shared_ptr<Component>> getComponentList();
  void addComponent(std::shared_ptr<Component> new_component);

private:
  std::vector<std::shared_ptr<Component>> m_components;
};

#endif
