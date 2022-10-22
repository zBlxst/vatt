#include <GameObject.hpp>
#include <vector>
#include <memory>

const std::vector<std::shared_ptr<Component>> GameObject::getComponentList() {
    return m_components;
}

void GameObject::addComponent(std::shared_ptr<Component> new_component) {
    m_components.push_back(new_component);
}
