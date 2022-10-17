// -*- lsst-c++ -*-

#include "Player.hpp"

sf::Texture Player::player_texture;

void Player::loadAssets(){
    Player::player_texture.loadFromFile("assets/test_image.jpg");
}

Player::Player(float x, float y, float width, float height) : 
    RectangleEntity(x, y, width, height), m_speed_y(0), m_graphic_component(GraphicComponent("assets/test_image.jpg")){ 
    this->m_graphic_component.loadAssets();
}


void Player::jump(Board &board, double power){   
    if(power <= 0){
        return;
    } 
    if(power > 1){
        power = 1;
    }
    power = pow(power, 0.4);
    if(board.isOnAPlatform(*this)){
        m_speed_y = -power * BASE_JUMP_HEIGHT * Board::TOTAL_VERTICAL_DIV;
    }
    //Cannot jump if the player is not on the ground.
}

/**
 * @brief Tries to move the player vertically to new_y, unless a platform hinders the move.
 * 
 * @param new_y The vertical coordinate the player must move to.
 * Should be computed with m_speed_y
 */
void Player::fall(Board &board, float new_y){
    if(board.isOnAPlatform(*this) && new_y > getY()){
        m_speed_y = 0;
        return;
    }

    Platform platform = Platform::dummyPlatform();  
    Player test(getX(), new_y, getWidth(), getHeight());

    if(board.isCollidingPlatform(test, &platform)){
        if (platform.getBottom() <= getY()){
            //Below the platform, cannot go through it.
            new_y = platform.getBottom() + 1;
        }else if(platform.getY() >= getY()) {
            //The player is on a platform again
            new_y = platform.getY() - getHeight() - 1;
        }
        m_speed_y = 0;
    }
    setY(new_y);

}

bool Player::tick(Board &board, double elapsed){
    m_speed_y += Board::GRAVITY_ACCELERATION * elapsed;
    fall(board, getY() + m_speed_y * elapsed); 
    return getY() <= Board::TOTAL_VERTICAL_DIV;
}

sf::Sprite Player::getScaledSprite(sf::FloatRect scaled_rect){
    sf::Sprite sprite = m_sprite;
    sprite.setPosition(scaled_rect.left, scaled_rect.top);

    sf::FloatRect size = sprite.getGlobalBounds();
    sprite.scale(scaled_rect.width / size.width, scaled_rect.height / size.height);

    return sprite;
}

