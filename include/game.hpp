#ifndef GAME_HPP
#define GAME_HPP

#include "map.hpp"
#include "snake.hpp"
#include "bitmap.hpp"
#include "screen.hpp"
#include "touch.hpp"
#include "food.hpp"
#include <thread>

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
    Food * _food;
    TouchEvent * _touch;
    std::thread _touchThread;

    void touchHandler(); // 触摸处理线程函数
    Direction detectSwipeDirection(const Point& start, const Point& end); // 检测滑动方向
};

#endif