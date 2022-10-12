// -*- lsst-c++ -*-

#include "view_board.hpp"
#include <string> 

sf::Font init_font(){
    
    sf::Font font;
    font.loadFromFile("assets/arial.ttf");
    return font;

}

sf::Font font = init_font();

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

sf::FloatRect scale(sf::RenderWindow &window, Hitbox rect) {
    float scale_X = (float)window.getSize().x / Board::TOTAL_HORIZONTAL_DIV;
    float scale_Y = (float)window.getSize().y / Board::TOTAL_VERTICAL_DIV;
    return sf::FloatRect(scale_X * rect.getX(), scale_Y * rect.getY(), scale_X * rect.getWidth(), scale_Y * rect.getHeight());
}

void draw_sprite(sf::RenderWindow &window, sf::Sprite sprite, sf::FloatRect rect){

    sprite.setPosition(rect.left, rect.top);
    sf::FloatRect size = sprite.getGlobalBounds();
    sprite.scale(rect.width / size.width, rect.height / size.height);

    window.draw(sprite);
}

void draw_sprite(sf::RenderWindow &window, sf::Sprite sprite, Hitbox rect){
    draw_sprite(window, sprite, scale(window, rect));
}

void draw_board(sf::RenderWindow &window, Board board)
{
    window.clear();

    sf::Sprite background_sprite = get_background_sprite(board);
    draw_sprite(window, background_sprite, sf::FloatRect(0, 0, window.getSize().x, window.getSize().y));

    for(Platform platform : Platform::getAllInstances()) {
        sf::Sprite platform_sprite = get_platform_sprite(board, platform);

        sf::FloatRect rect = scale(window, platform.getHitBox());
        platform_sprite.setTextureRect({0, 0, (int)rect.width, (int)rect.height});
        draw_sprite(window, platform_sprite, rect);
    }

    for(Player player : Player::getAllInstances()){
        sf::Sprite player_sprite = get_player_sprite(board, player);
        draw_sprite(window, player_sprite, player.getHitBox());    
    }

    sf::Text text;
    text.setFont(font);
    text.setString("Score: " + std::to_string((int) board.getScore()));
    text.setFillColor(sf::Color::Black);
    text.setPosition({20, 20});
    text.setCharacterSize(24);
    text.setStyle(sf::Text::Bold);
    window.draw(text);
   
}
