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

void Player::startJump(GameManager &board){   
    if(m_rolling){
        return;
    }

    if(board.isOnAPlatform(*this, NULL)){
        m_gliding = BASE_GLIDE_POWER;
        m_speed_y = -BASE_JUMP_SPEED;
    }
    //Cannot jump if the player is not on the ground.
}

void Player::stopJump(GameManager &board){
    m_gliding = 0;
}

/**
 * @brief Tries to move the player vertically to new_y, unless a platform hinders the move.
 * 
 * @param new_y The vertical coordinate the player must move to.
 * Should be computed with m_speed_y
 */
void Player::fall(GameManager &board, float new_y){
 
    Platform platform = Platform::dummyPlatform();  

    if(board.isOnAPlatform(*this, &platform) && m_speed_y > 0){
        if(m_rolling){
            setHeight(m_base_height / 2);
            setY(platform.getY() - getHeight() - GameManager::FLOOR_POSITION); 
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
            new_y = platform.getBottom() + GameManager::FLOOR_POSITION;
        }else if(platform.getY() >= getY()) {
            //The player is on a platform again
            new_y = platform.getY() - getHeight() - GameManager::FLOOR_POSITION;
        }
        m_speed_y = 0;
    }

    setY(new_y);

}

bool Player::tick(GameManager &board, double elapsed){
    
    fall(board, getY() + m_speed_y * elapsed); 
    
    m_speed_y += GameManager::GRAVITY_ACCELERATION * elapsed;
    if(m_gliding > 0){
        m_speed_y -= m_gliding * elapsed;
        m_gliding -= Player::BASE_GLIDE_POWER * elapsed / Player::MAX_GLIDE_DURATION;
    }

    if(m_rolling && !m_fall_rolling){
        m_fall_rolling = true;
        m_speed_y += Player::ROLL_FALL_SPEED;
    }

  
    return getY() <= GameManager::TOTAL_VERTICAL_DIV;
}

sf::Sprite Player::getScaledSprite(sf::FloatRect scaled_rect) {
    m_sprite.setPosition(scaled_rect.left, scaled_rect.top);

    sf::FloatRect size = m_sprite.getGlobalBounds();
    m_sprite.scale(scaled_rect.width / size.width, scaled_rect.height / size.height);

    return m_sprite;
}

void Player::startRoll(GameManager &board){
    if(m_gliding > 0){
        return;
    }
    m_rolling = true;
}

void Player::stopRoll(GameManager &board){
    m_rolling = false;
    setY(getBottom() - m_base_height);
    setHeight(m_base_height);
}
