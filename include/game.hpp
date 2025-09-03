#ifndef GAME_HPP
#define GAME_HPP

#include "map.hpp"
#include "snake.hpp"
#include "bitmap.hpp"
#include "screen.hpp"

class Game
{
public:
    Game();
    ~Game();
    void drawUI();
    void run();
private:
    Map * _map;
    Snake * _snake;
};

#endif