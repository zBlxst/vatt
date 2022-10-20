// -*- lsst-c++ -*-


#include "GameManager.hpp"
#include "PlatformGenerator.hpp"
#include <cmath>

#include <chrono>
#include <iostream>
#endif

sf::Font GameManager::font;
sf::Texture GameManager::background_texture;

void GameManager::loadAssets(){
        
    GameManager::font.loadFromFile("assets/arial.ttf");
    //https://www.freepik.com/free-vector/silhouette-skyline-illustration_3786385.htm#query=city%20outline&position=3&from_view=keyword
    //Image by rawpixel.com on Freepik
    GameManager::background_texture.loadFromFile("assets/background.jpg");
    
    Platform::loadAssets();
    Player::loadAssets();
}

GameManager::GameManager(unsigned int seed, unsigned int num_players /*= 1*/) : m_score(0),
                                                                    m_random_generator(seed),
                                                                    m_platform_generator(*this)
{
    if(num_players == 0){
        throw "There must be at least one player";
    }
    if(num_players != 1){
        throw "Multiplayer not yet implemented"; //TODO
    }   

    if(seed == 0){
        auto now = std::chrono::system_clock::now().time_since_epoch();
        seed = (unsigned int)std::chrono::duration_cast<std::chrono::seconds>(now).count();
        m_random_generator.seed(seed);
    }

    const int width = GameManager::TOTAL_HORIZONTAL_DIV;
    const int height = GameManager::TOTAL_VERTICAL_DIV;

    const float player_x = width / 50.0;
    const float player_y = height * 0.9 - PLAYER_HEIGHT;
    //TODO: In multiplayer mode: Should not use the same start location for each player

    for(unsigned int i = 0; i < num_players; i++){
        m_players.push_back(Player(player_x, player_y, PLAYER_WIDTH, PLAYER_HEIGHT));
    }

    //Start with 2 platforms.
     m_platforms.push_back(Platform(0, player_y + PLAYER_HEIGHT + GameManager::FLOOR_POSITION, width / 3.0, Platform::PLATFORM_HEIGHT));
     m_platforms.push_back(Platform(1.5 * width / 3.0, height * 0.7, width / 4.0, Platform::PLATFORM_HEIGHT));

    m_platform_generator.startGeneration();

    while(needsNewPlatform());

}

GameManager::~GameManager(){
    m_platform_generator.stopGeneration();
}

double GameManager::getGameSpeed() const {
    //10 seconds for the right-most point of the screen to disappear on the left.
    return (1 + log(m_score / 50 + 1)) * TOTAL_HORIZONTAL_DIV / 10.0; //TODO: increase with score
}

double GameManager::getScore() const {
    return m_score;
}

bool GameManager::isOnAPlatform(const Player &player, Platform *ret_platform) const {
    for(const Platform &platform : m_platforms){
        if(platform.getX() <= player.getRight()
                && platform.getRight() >= player.getX()
                && platform.getY() > player.getBottom()
                && platform.getY() <= player.getBottom() + FLOOR_POSITION){
            if(ret_platform != NULL){
                *ret_platform = platform;
            }
            return true;
        }
    }
    return false;
}

bool GameManager::isCollidingPlatform(const Player &player, Platform *ret_platform) const {
    for(const Platform &platform : m_platforms) { 
        if(platform.isColliding(player)){
            if(ret_platform != NULL){
                *ret_platform = platform;
            }
            return true;
        }
    }
    return false;
}
/**
 * @brief Updates the game
 * 
 * @param elapsed 
 * @return true if the game may continue
 * @return false if the player has lost 
 */
bool GameManager::tick(double elapsed) {
    double speed = elapsed * getGameSpeed();

    bool alive = true;

    //TODO: when implementing multiple users, check who has lost.
    std::vector<Platform> temp;  
    for(Platform &platform : m_platforms){
        platform.move(-speed, 0);

        for(Player &player : m_players){
            if(platform.isColliding(player)){        
                alive = false;
            }
        }

        if(platform.getRight() >= -GameManager::TOTAL_HORIZONTAL_DIV){
            temp.push_back(platform);
        }
    }
    m_platforms = temp;

    for(Player &player : m_players){
        alive = player.tick(*this, elapsed) && alive;      
    }
   
    m_score += elapsed;
  
    while(needsPlatformCritical())
#if _DEBUG
    {
        std::cout << "Unexpectedly waiting for platforms to be generated!" << std::endl;
    }
#else
;
#endif
  
    return alive;

}

Player &GameManager::getPlayer(int id) {
    return m_players[id];
}

const Platform &GameManager::getLastPlatform() const {
    return m_platforms.back();
}

void GameManager::addPlatform(const Platform &newPlatform){
    m_platforms.push_back(newPlatform);
}

sf::Sprite GameManager::getBackgroundSprite(sf::RenderWindow &window) {
    m_backgroundSprite.setTexture(background_texture);
    m_backgroundSprite.setPosition(0, 0);

    sf::Vector2u windowSize = window.getSize();
    sf::FloatRect size = m_backgroundSprite.getGlobalBounds();
    m_backgroundSprite.scale(windowSize.x / size.width, windowSize.y / size.height);
    return m_backgroundSprite;
}


void GameManager::draw(sf::RenderWindow &window){

    window.clear();

    sf::Sprite background_sprite = getBackgroundSprite(window);
    window.draw(background_sprite);
    
    for(Platform &platform : m_platforms) {
        sf::Sprite platform_sprite = platform.getSprite(window);
        window.draw(platform_sprite);
    }

    for(Player &player : m_players){
        sf::FloatRect window_rect = player.scale(window);
        sf::Sprite player_sprite = player.m_graphic_component.getScaledSprite(window_rect);
        window.draw(player_sprite); 
    }

    sf::Text text;
    text.setFont(GameManager::font);
    text.setString("Score: " + std::to_string((int) getScore()));
    text.setFillColor(sf::Color::Black);
    text.setPosition({20, 20});
    text.setCharacterSize(24);
    text.setStyle(sf::Text::Bold);
    window.draw(text);

}

double GameManager::randDouble(double min, double max){
    if(min == max){
        return min;
    }
    if(min > max){
#ifdef _DEBUG
         std::cout << "In randDouble: Min must be lower than max." << std::endl;
#endif
         throw "Min must be lower than max.";
    }

    return m_real_distrib(m_random_generator, 
                        std::uniform_real_distribution<>::param_type(min, max));

}

bool GameManager::needsNewPlatform() const {
    return m_platforms.back().getX() <= 2 * GameManager::TOTAL_HORIZONTAL_DIV;
}

bool GameManager::needsPlatformCritical() const {
    return m_platforms.back().getRight() <= GameManager::TOTAL_HORIZONTAL_DIV;
}

void GameManager::game_loop(){
    TimePoint last_tick = SystemClock::now();
    while(m_alive){  
        TimePoint cur_time = SystemClock::now();
        std::chrono::duration<double> elapsed = cur_time - last_tick;
        if(!tick(elapsed.count())){
            std::cout << "Lost the game" << std::endl;
            m_alive = false;
        }

        if(m_alive && !m_running){
            while(m_alive && !m_running);
            last_tick = SystemClock::now();
        }else{
            last_tick = cur_time;
        }
       

    }
}

void GameManager::startGame(){
    if(m_alive){
        return;
    }
    if(m_score > 0){
        throw "Game already started";
    }

    m_alive = true;
    m_running = true;

    m_looper = std::thread(&GameManager::game_loop, this);
}

void GameManager::stopGame(){
    m_alive = false;
    if(m_looper.joinable()){
        m_looper.join();
    }
}

void GameManager::pauseGame(){
    m_running = false;
}
void GameManager::resumeGame(){
    m_running = true;
}
void GameManager::pauseOrResumeGame(){
    m_running = !m_running;
}

bool GameManager::isAlive(){
    return m_alive;
}

void GameManager::notifyKeyPressed(const sf::Keyboard::Key &key){
    switch (key){
        case sf::Keyboard::Space:
            getPlayer(0).startJump(*this);    
            break;
        case sf::Keyboard::Down:
            getPlayer(0).startRoll(*this);  
            break;
        case sf::Keyboard::Escape:
            pauseOrResumeGame();
            break;
        default:
            break;
    }
}

void GameManager::notifyKeyReleased(const sf::Keyboard::Key &key){
    switch(key){
        case sf::Keyboard::Space:                   
            getPlayer(0).stopJump(*this);
            break;
        case sf::Keyboard::Down:
            getPlayer(0).stopRoll(*this);  
            break;
        default:
            break;
    }
}

void GameManager::notifyEvent(const sf::Event &event){
    switch(event.type){
        case sf::Event::KeyPressed:
            notifyKeyPressed(event.key.code);
            break;
        case sf::Event::KeyReleased:
            notifyKeyReleased(event.key.code);
            break;
        default:
            break;            
    }
}