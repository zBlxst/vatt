#include <SFML/Graphics.hpp>
#include <filesystem>

#include <Transform.hpp>

#ifdef _WIN32
typedef std::string filesystem_path;
#else
typedef std::filesystem::path filesystem_path;
#endif

class GraphicComponent {

    public:
        GraphicComponent(filesystem_path path);
        
        // this is only temporary and we need to create a Transform class asap
        Transform m_transform;


        void loadAssets();
        sf::Sprite getSprite();
        sf::Sprite getScaledSprite(sf::FloatRect scale_rect);
        
    private:
        filesystem_path m_path;
        sf::Sprite m_sprite;
        sf::Texture m_texture;
};




