#include <SFML/Graphics.hpp>
#include <filesystem>

class GraphicComponent {

    public:
        GraphicComponent(std::filesystem::path path);
        
        // this is only temporary and we need to create a Transform class asap
        int m_x_pos;
        int m_y_pos;


        void loadAssets();
        sf::Sprite getSprite();
        sf::Sprite getScaledSprite(sf::FloatRect scale_rect);
        
    private:
        std::filesystem::path m_path;
        sf::Sprite m_sprite;
        sf::Texture m_texture;
};




