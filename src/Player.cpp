// -*- lsst-c++ -*-

#include "Player.hpp"

sf::Texture Player::player_texture;

void Player::loadAssets(){
    Player::player_texture.loadFromFile("assets/player.png");
}

Player::Player(float x, float y, float width, float height) : 
    RectangleEntity(x, y, width, height), m_speed_y(0), m_graphic_component(GraphicComponent("assets/test_image.jpg")){ 
    this->m_graphic_component.loadAssets();
}


void Player::startJump(Board &board){   
    if(m_rolling){
        return;
    }

    if(board.isOnAPlatform(*this, NULL)){
        m_gliding = BASE_GLIDE_POWER;
        m_speed_y = -BASE_JUMP_SPEED * Board::TOTAL_VERTICAL_DIV;
    }
    //Cannot jump if the player is not on the ground.
}

void Player::stopJump(Board &board){
    m_gliding = 0;
}

/**
 * @brief Tries to move the player vertically to new_y, unless a platform hinders the move.
 * 
 * @param new_y The vertical coordinate the player must move to.
 * Should be computed with m_speed_y
 */
void Player::fall(Board &board, float new_y){    
    Platform platform = Platform::dummyPlatform();  

    if(board.isOnAPlatform(*this, &platform) && m_speed_y > 0){
        if(m_rolling){
            setHeight(m_base_height / 2);
            setY(platform.getY() - getHeight() - Board::FLOOR_POSITION); 
        }
        m_speed_y = 0; 
        m_fall_rolling = false;
        return;
    }

    m_fall_rolling = m_fall_rolling || m_rolling;

    Player test(getX(), new_y, getWidth(), getHeight());

    if(board.isCollidingPlatform(test, &platform)){
        if (platform.getBottom() <= getY()){
            //Below the platform, cannot go through it.
            new_y = platform.getBottom() + Board::FLOOR_POSITION;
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
    if(m_gliding > 0){
        m_speed_y -= m_gliding * Board::GRAVITY_ACCELERATION * elapsed;
        m_gliding -= elapsed / Player::MAX_GLIDE_DURATION;
    }

    if(m_rolling && !m_fall_rolling){
        m_fall_rolling = true;
        m_speed_y += Player::ROLL_FALL_SPEED * Board::TOTAL_VERTICAL_DIV;
    }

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


void Player::startRoll(Board &board){
    if(m_gliding > 0){
        return;
    }
    m_rolling = true;
}

void Player::stopRoll(Board &board){
    m_rolling = false;
    setY(getBottom() - m_base_height);
    setHeight(m_base_height);
}
