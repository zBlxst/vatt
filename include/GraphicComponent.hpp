#include <SFML/Graphics.hpp>
#include <filesystem>

#include <Transform.hpp>

class GraphicComponent {

    public:
        GraphicComponent(std::filesystem::path path);
        
        // this is only temporary and we need to create a Transform class asap
        Transform m_transform;


        void loadAssets();
        sf::Sprite getSprite();
        sf::Sprite getScaledSprite(sf::FloatRect scale_rect);
        
    private:
        std::filesystem::path m_path;
        sf::Sprite m_sprite;
        sf::Texture m_texture;
};




