// -*- lsst-c++ -*-

#define _PLAT_GEN_NO_ENFORCEMENT false
#if _PLAT_GEN_NO_ENFORCEMENT
#warning "Platform generation is not enforced (probable bug)"
#endif

#include "GameManager.hpp"
#include "PlatformGenerator.hpp"
#include <cmath>
#include <iostream>
#include <time.h>
#include <stdexcept>

sf::Font GameManager::font;
sf::Texture GameManager::background_texture;

void GameManager::loadAssets(){
        
    GameManager::font.loadFromFile("assets/arial.ttf");
    //https://www.freepik.com/free-vector/silhouette-skyline-illustration_3786385.htm#query=city%20outline&position=3&from_view=keyword
    //Image by rawpixel.com on Freepik
    GameManager::background_texture.loadFromFile("assets/background.jpg");
    
    Platform::loadAssets();
}

GameManager::GameManager(unsigned int seed /* = 0 */, unsigned int num_players /*= 1*/) :
                                                                    m_random_generator(seed),
                                                                    m_platform_generator(*this)
{
    if(num_players == 0){
        throw std::logic_error("GameManager: There must be at least one player");
    }
    if(num_players != 1){
        throw std::logic_error("GameManager: Multiplayer not yet implemented"); //TODO
    }   

    if(seed == 0){
        seed = m_time_manager.getCurrentTime().time_since_epoch();
        m_random_generator.seed(seed);
    }

    const int width = GameManager::TOTAL_HORIZONTAL_DIV;
    const int height = GameManager::TOTAL_VERTICAL_DIV;

    const double player_x = width / 50.0;
    const double player_y = height * 0.9 - PLAYER_HEIGHT;
    //TODO: In multiplayer mode: Should not use the same start location for each player

    for(unsigned int i = 0; i < num_players; i++){
        m_players.push_back(Player(player_x, player_y, PLAYER_WIDTH, PLAYER_HEIGHT));
    }

    //Start with an initial platform
    Platform plat(0, 0, width / 3.0, Platform::PLATFORM_HEIGHT);
    plat.putJustBelow(m_players[0]);
    m_platforms.push_back(plat);

  //   m_platforms.push_back(Platform(1.5 * width / 3.0, height * 0.7, width / 4.0, Platform::PLATFORM_HEIGHT));

    m_platform_generator.startGeneration();

#if !_PLAT_GEN_NO_ENFORCEMENT
    while(needsNewPlatform());
#endif

}

GameManager::~GameManager(){
    if(m_alive){
        stopGame();
    }
    if(m_looper.joinable()){
        m_looper.join();
    }
    m_platform_generator.stopGeneration();
}

double GameManager::getGameSpeed() const {
    return TOTAL_HORIZONTAL_DIV / 10.0; //TODO
#ifdef _TEST
    if(!m_player_running){
        return 0;
    }
#endif
    //Initially 10 seconds for the right-most point of the screen to disappear on the left.
    return (1 + log(m_score / 50 + 1)) * TOTAL_HORIZONTAL_DIV / 10.0;
}

double GameManager::getScore() const {
    return m_score;
}

bool GameManager::isOnAPlatform(const Player &player, Platform *ret_platform) const {
    for(const Platform &platform : m_platforms){
        if(platform.getX() <= player.getRight()
                && platform.getRight() >= player.getX()
                && player.isJustAbove(platform)){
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
    m_plat_mutex.lock();
    for(Platform &platform : m_platforms){
        platform.move(-speed, 0);

        for(Player &player : m_players){
            if(platform.isColliding(player)){   
#if _DEBUG
                std::cout << "Player " << player << " died after a collision with: " << platform << std::endl;
#endif  
                alive = false;
            }
        }

        if(platform.getRight() >= -GameManager::TOTAL_HORIZONTAL_DIV){
            temp.push_back(platform);
        }
    }
    m_platforms = temp;
    m_plat_mutex.unlock();

    if(!alive){
        return false;
    }

    for(Player &player : m_players){
        alive = player.tick(*this, elapsed) && alive;      
    }
   
    m_score += elapsed;

    return alive;

}

Player &GameManager::getPlayer(int id) {
    return m_players[id];
}

const Platform &GameManager::getLastPlatform() {
    m_plat_mutex.lock();
    const Platform &plat = m_platforms.back();
    m_plat_mutex.unlock();
    return plat;
}
    
#ifdef _TEST
    void GameManager::addPlatform(Platform &newPlatform, bool should_jump, double t_0, double T_p) {
#else
    void GameManager::addPlatform(Platform &newPlatform) {
#endif
    m_plat_mutex.lock();
#ifdef _TEST
    Platform &plat = m_platforms.back();    
    plat._test_should_jump = should_jump;
    plat._test_exp_gliding_time = t_0;
    plat._test_exp_landing_time = T_p;
    newPlatform._test_id = plat._test_id + 1;
#endif
    m_platforms.push_back(newPlatform);
    m_plat_mutex.unlock();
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
         throw std::logic_error("GameManager::randDouble: Min must be lower than max.");
    }

    return m_real_distrib(m_random_generator, 
                        std::uniform_real_distribution<>::param_type(min, max));

}

bool GameManager::needsNewPlatform() const {
    return m_platforms.back().getX() <= 2 * GameManager::TOTAL_HORIZONTAL_DIV;
}

bool GameManager::needsPlatformCritical() const {
#if _PLAT_GEN_NO_ENFORCEMENT
    return false;
#endif
    return m_platforms.back().getRight() <= GameManager::TOTAL_HORIZONTAL_DIV;
}

void GameManager::game_loop(){
    TimePoint last_tick = m_time_manager.getCurrentTime();
    while(m_alive){  
        TimePoint cur_time = m_time_manager.getCurrentTime();
        double elapsed = cur_time - last_tick;
        if(!tick(elapsed)){
            std::cout << "Lost the game" << std::endl;
            m_alive = false;
        }

        if(m_alive && !m_running){
            while(m_alive && !m_running);
            last_tick = m_time_manager.getCurrentTime();
        }else{
            last_tick = cur_time;
        }
         
        while(m_alive && needsPlatformCritical())
#ifdef _DEBUG
        {
            std::cout << "Unexpectedly waiting for platforms to be generated!" << std::endl;
        }
#else
;
#endif
  
    }
    onGameStopped();
}

void GameManager::onGameStopped() {
    m_platform_generator.stopGeneration();
    for(OnGameStoppedListener &listener : m_game_stop_listeners) {
        listener(*this);
    }
}

void GameManager::startGame() {
    if(m_alive){
        return;
    }
    if(m_score > 0){
        throw std::logic_error("GameManager::startGame: Game already started");
    }

    m_alive = true;
    m_running = true;

    m_looper = std::thread([this](){ this->game_loop(); });
}

void GameManager::stopGame() noexcept {
    m_alive = false;
    if(m_looper.joinable()){
        m_looper.join();
    }
    onGameStopped();
}

void GameManager::pauseGame() noexcept {
    m_running = false;
}
void GameManager::resumeGame() noexcept {
    m_running = true;
}
void GameManager::pauseOrResumeGame() noexcept {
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

TimeManager &GameManager::getTimeManager() {
    return m_time_manager;
}

void GameManager::setTimeManager(const TimeManager &timeManager){
    m_time_manager = timeManager;
}

void GameManager::addGameStoppedListener(const OnGameStoppedListener &listener){
    m_game_stop_listeners.push_back(listener);
}

#ifdef _TEST
void GameManager::stopRunning(){
    m_player_running = false;
}
#endif