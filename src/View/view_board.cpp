#include "view_board.hpp"

sf::Sprite create_sprite_from_asset(std::string asset, bool repeated){
    sf::Texture *texture = new sf::Texture();
    texture->loadFromFile("assets/" + asset);
    texture->setRepeated(repeated);

    sf::Sprite sprite;
    sprite.setTexture(*texture);

    return sprite;
}
//https://www.freepik.com/free-vector/silhouette-skyline-illustration_3786385.htm#query=city%20outline&position=3&from_view=keyword
//Image by rawpixel.com on Freepik
const sf::Sprite DEFAULT_BACKGROUND_SPRITE = create_sprite_from_asset("background.jpg", false);
//https://www.flaticon.com/free-icons/wall Wall icons created by Smashicons - Flaticon<
const sf::Sprite DEFAULT_PLATFORM_SPRITE = create_sprite_from_asset("brickwall.jpg", true);
const sf::Sprite DEFAULT_PLAYER_SPRITE = create_sprite_from_asset("test_image.jpg", false);



sf::Sprite get_background_sprite(Board board) {
    //TODO: animate.
    return DEFAULT_BACKGROUND_SPRITE;
}


sf::Sprite get_platform_sprite(Board board, Platform platform) {
    //TODO: change to implement multiple styles / themes
    //The arguments may help to choose the theme.
    return DEFAULT_PLATFORM_SPRITE;
}

sf::Sprite get_player_sprite(Board board, Player player){
    //TODO: animate
    return DEFAULT_PLAYER_SPRITE;
}

void draw_sprite(sf::RenderWindow &window, sf::Sprite sprite, int x, int y, int width, int height){
    sprite.setPosition(x, y);
    sf::FloatRect size = sprite.getGlobalBounds();
    sprite.scale(width / size.width, height / size.height);

    window.draw(sprite);
}

void draw_board(sf::RenderWindow &window, Board board)
{
    window.clear();

     sf::Sprite background_sprite = get_background_sprite(board);
    draw_sprite(window, background_sprite, 0, 0,
                                        window.getSize().x, window.getSize().y);

    for(Platform *platform : Platform::getAllInstances()) {
        sf::Sprite platform_sprite = get_platform_sprite(board, *platform);
        platform_sprite.setTextureRect({0, 0, platform->getWidth(), platform->getHeight()});
        draw_sprite(window, platform_sprite, platform->getX(), platform->getY(),
                                             platform->getWidth(), platform->getHeight());
    }

    Player player = board.getPlayer();
    sf::Sprite player_sprite = get_player_sprite(board, player);
    draw_sprite(window, player_sprite, player.getX(), player.getY(), player.getWidth(), player.getHeight());
    
}
