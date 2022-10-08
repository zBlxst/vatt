#include <SFML/Graphics.hpp>
#include "Board.hpp"
#include "view_board.hpp"
#include "Platform.hpp"

int main()
{
    sf::VideoMode screen = sf::VideoMode::getDesktopMode();
    sf::VideoMode windowSize(screen.width *0.9, screen.height *0.9);
    sf::RenderWindow window(windowSize, "VATT");

    int player_width = windowSize.width / 30, player_height = windowSize.height / 10;
    int player_start_Y = windowSize.height * 0.9 - player_height;

    Board board(20, player_start_Y, player_width, player_height);

    //TODO: generate random platforms
    Platform test_platform(20, player_start_Y + player_height, windowSize.width / 3, 20);
    Platform test_platform2(3 * windowSize.width / 4, windowSize.height / 2, windowSize.width / 4, 20);
  
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        
        draw_board(window, board);
        window.display();

    }

    return 0;
}
