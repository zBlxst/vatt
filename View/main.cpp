#include <SFML/Graphics.hpp>
#include <iostream>
#include "../Controller/hitbox.hpp"

int main()
{
    Hitbox h1 = Hitbox(0, 100, 500, 100);
    Hitbox h2 = Hitbox(100, 0, 100, 500);
    std::cout << h1.isColliding(h2) << std::endl;
    std::cout << h2.isColliding(h1) << std::endl;



    return 0;
}