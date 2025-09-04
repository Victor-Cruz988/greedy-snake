#ifndef GAME_HPP
#define GAME_HPP

#include "map.hpp"
#include "bitmap.hpp"
#include "screen.hpp"
#include "touch.hpp"
#include "food.hpp"
#include <thread>

class Snake; // 前向声明

class Game
{
public:
    Game();
    ~Game();
    void drawUI();
    void run();
    void updateScore(); // 更新分数显示
    void snakeDie();
    
private:
    Map * _map;
    Snake * _snake;
    Food * _food;
    int _score;
    TouchEvent * _touch;
    std::thread _touchThread;
    bool _gameStart;
    bool _gameOver;

    // void swipeHandler(); // 触摸处理线程函数
    // Direction detectSwipeDirection(const Point& start, const Point& end); // 检测滑动方向
    void touchHandler();
};

#endif