#include "game.hpp"
#include <iostream>
#include <thread>
#include <cmath>
using namespace std;

Game::Game()
{
    cout << "游戏初始化" << endl;
    _map = new Map;
    _snake = new Snake(_map);
    _touch = new TouchEvent();
    _food = new Food(_map);
}

Game::~Game()
{
    cout << "游戏结束" << endl;
    delete _map;
    delete _snake;
    delete _touch;
}

void Game::drawUI()
{
    cout << "绘制用户界面" << endl;
    // Bitmap bg("./images/bk.bmp");
    Screen *screen = Screen::getInstance();
    // bg.draw(*screen);
    Bitmap side("./images/side.bmp");
    side.draw(*screen, Point(640, 0));
}

void Game::touchHandler()
{
    Point startPos, endPos;
    bool touchStarted = false;
    while (true)
    {
        Point currentPos = _touch->getPos();
        if (!touchStarted)
        {
            // 记录触摸开始位置
            startPos = currentPos;
            touchStarted = true;
        }
        else
        {
            // 计算距离，判断是否完成滑动
            int deltaX = currentPos.x() - startPos.x();
            int deltaY = currentPos.y() - startPos.y();
            int distance = sqrt(deltaX * deltaX + deltaY * deltaY);

            // 滑动距离阈值
            const int SWIPE_THRESHOLD = 100;

            if (distance > SWIPE_THRESHOLD)
            {
                // 检测滑动方向
                Direction newDirection = detectSwipeDirection(startPos, currentPos);

                // 延时
                std::this_thread::sleep_for(std::chrono::milliseconds(50));

                // 设置蛇的新方向
                _snake->setDirection(newDirection);

                // 重置触摸状态
                touchStarted = false;

                cout << "滑动方向: " << (int)newDirection << endl;
            }
        }
    }
}

Direction Game::detectSwipeDirection(const Point &start, const Point &end)
{
    int deltaX = end.x() - start.x();
    int deltaY = end.y() - start.y();

    // 判断水平还是垂直滑动（取绝对值较大的方向）
    if (abs(deltaX) > abs(deltaY))
    {
        // 水平滑动
        return (deltaX > 0) ? Direction::RIGHT : Direction::LEFT;
    }
    else
    {
        // 垂直滑动
        return (deltaY > 0) ? Direction::DOWN : Direction::UP;
    }
}

void Game::run()
{
    cout << "游戏正在运行" << endl;
    // clean screen
    Screen *screen = Screen::getInstance();
    screen->clear();

    _map->draw();
    drawUI();
    _snake->draw();
    _food->draw(); // 绘制食物

    _touchThread = std::thread(&Game::touchHandler, this);
    _touchThread.detach();

    while (true)
    {
        // 检查蛇是否吃到食物
        if (_food->isAt(_snake->getHeadPosition()))
        {
            cout << "蛇吃到食物！" << endl;
            _snake->grow();    // 蛇增长
            _food->generate(); // 生成新食物
            _food->draw();     // 绘制新食物
        }
        _snake->move();
        _snake->draw();

        std::this_thread::sleep_for(std::chrono::milliseconds(_snake->speed()));
    }
}
