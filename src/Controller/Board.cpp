#include "Board.hpp"

Board::Board(int width, int height) :
    player_width(width / 30), player_height(height / 10),
    player_x (width / 50), player_start_y(height * 0.9 - player_height),

    m_player(Player(player_x, player_start_y, player_width, player_height)),
    m_score(0),
    m_width(width),
    m_height(height)
{

    //TODO: generate random platforms
    //Note: platforms are freed in Platform::movePlatforms
    new Platform(0, player_start_y + player_height + 1, m_width / 3, 20);
    new Platform(1.5 * m_width / 3, m_height * 0.7, m_width / 4, 20);

}

bool Board::tick(double elapsed){
    double speed = elapsed * getGameSpeed();

    if(!Platform::movePlatforms((float)speed * pixelsPerHorizontalDiv())){
        return false;
    }
    
    m_player.tick(elapsed, pixelsPerVerticalDiv());

    if(m_player.getY() > m_height){
        return false;
    }

    m_score += speed;

    return true;

}