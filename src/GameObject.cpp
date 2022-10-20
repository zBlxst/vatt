#include <GameObject.hpp>
#include <vector>
#include <memory>

std::vector<std::shared_ptr<Component>> GameObject::getComponentList() {
    return m_components;
}
