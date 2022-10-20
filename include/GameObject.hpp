#include <Component.hpp>
#include <Transform.hpp>
#include <vector>
#include <memory>

class GameObject {

    public:
        Transform m_transform;
        std::vector<std::shared_ptr<Component>> getComponentList();
        void addComponent();

    private:
        std::vector<std::shared_ptr<Component>> m_components;
};
