// -*- lsst-c++ -*-


#include "Board.hpp"

Board::Board(unsigned int seed, unsigned int num_players /*= 1*/) :  m_score(0)
{
    if(num_players == 0){
        throw "There must be at least one player";
    }
    if(num_players != 1){
        throw "Multiplayer not yet implemented"; //TODO
    }

    srand(seed);

    const int width = Board::TOTAL_HORIZONTAL_DIV;
    const int height = Board::TOTAL_VERTICAL_DIV;

    float player_width = width / 30;
    float player_height = height / 10;

    float player_x = width / 50;
    float player_y = height * 0.9 - player_height;
    //TODO: In multiplayer mode: Should not use the same start location for each player

    for(unsigned int i = 0; i < num_players; i++){
        Player::createPlayer(player_x, player_y, player_width, player_height);
    }

    //Start with 2 platforms.
    Platform::createPlatform(0, player_y + player_height + 1, width / 3, Platform::PLATFORM_HEIGHT);
    Platform::createPlatform(1.5 * width / 3, height * 0.7, width / 4, Platform::PLATFORM_HEIGHT);

}

bool Board::tick(double elapsed){
    float speed = elapsed * getGameSpeed();

    //TODO: when implementing multiple users, check who has lost.
    if(!Platform::movePlatforms(speed)){
        return false;
    }

    if(!Player::updatePlayers(elapsed)){
        return false;
    }
    m_score += elapsed;
  
    Platform::generatePlatforms(*this);

    return true;

}