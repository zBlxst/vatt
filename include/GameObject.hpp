#include <Component.hpp>
#include <Transform.hpp>
#include <vector>
#include <memory>

class GameObject {

    public:
        Transform m_transform;
        const std::vector<std::shared_ptr<Component>> getComponentList();
        void addComponent(std::shared_ptr<Component> new_component);

    private:
        std::vector<std::shared_ptr<Component>> m_components;
};
