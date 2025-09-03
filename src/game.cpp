#include "game.hpp"
#include <iostream>
#include <thread>
using namespace std;

Game::Game()
{
    cout << "游戏初始化" << endl;
    _map = new Map;
    _snake = new Snake(_map);
}

Game::~Game()
{
    cout << "游戏结束" << endl;
    delete _map;
    delete _snake;
}

void Game::drawUI()
{
    cout << "绘制用户界面" << endl;
    // Bitmap bg("./images/bk.bmp");
    Screen* screen = Screen::getInstance();
    // bg.draw(*screen);
    Bitmap side("./images/side.bmp");
    side.draw(*screen, Point(640, 0));
}

void Game::run()
{
    cout << "游戏正在运行" << endl;
    //clean screen
    Screen* screen = Screen::getInstance();
    screen->clear();

    _map->draw();
    drawUI();
    _snake->draw();

    while(1)
    {
        _snake->move();
        _snake->draw();

        std::this_thread::sleep_for(std::chrono::milliseconds(_snake->speed()));
    }
}