#include "game.hpp"
#include "snake.hpp"
#include <iostream>
#include <thread>
#include <cmath>
#include <fstream>
using namespace std;

Game::Game() : _score(0), _gameStart(false), _gameOver(false)
{
    cout << "游戏初始化" << endl;
    _map = new Map;
    _snake = new Snake(_map, this);
    _touch = new TouchEvent();
    _food = new Food(_map);

    _highScore = loadHighScore();

    drawUI();
}

Game::~Game()
{
    cout << "游戏结束" << endl;
    delete _food;
    delete _map;
    delete _snake;
    delete _touch;
}

void Game::drawUI()
{
    cout << "绘制用户界面" << endl;

    Screen *screen = Screen::getInstance();
    screen->clear();
    _map->draw();

    Bitmap side("./images/side.bmp");
    side.draw(*screen, Point(640, 0));
    Bitmap zero("./images/0.bmp");
    zero.draw(*screen, Point(660, 80));
    zero.draw(*screen, Point(700, 80));
    zero.draw(*screen, Point(740, 80));

    _snake->draw();
}

int Game::loadHighScore()
{
    ifstream file("./score.txt");
    int score = 0;

    if (file.is_open())
    {
        file >> score;
        file.close();
        cout << "加载最高分: " << score << endl;
    }
    else
    {
        // 如果文件不存在，创建文件并写入0
        ofstream newFile("./score.txt");
        if (newFile.is_open())
        {
            newFile << "0";
            newFile.close();
            cout << "创建新的分数文件，初始分数: 0" << endl;
        }
    }

    return score;
}
void Game::saveHighScore(int score)
{
    if (score > _highScore)
    {
        _highScore = score;
        ofstream file("./score.txt");
        if (file.is_open())
        {
            file << score;
            file.close();
            cout << "新的最高分已保存: " << score << endl;
        }
        else
        {
            cout << "无法保存分数到文件" << endl;
        }
    }
}
void Game::displayRanking()
{
    Screen *screen = Screen::getInstance();
    
    // 加载数字图片
    Bitmap digits[10] = {
        Bitmap("./images/0.bmp"),
        Bitmap("./images/1.bmp"),
        Bitmap("./images/2.bmp"),
        Bitmap("./images/3.bmp"),
        Bitmap("./images/4.bmp"),
        Bitmap("./images/5.bmp"),
        Bitmap("./images/6.bmp"),
        Bitmap("./images/7.bmp"),
        Bitmap("./images/8.bmp"),
        Bitmap("./images/9.bmp")
    };
    
    // 计算最高分的各位数字
    int hundreds = (_highScore / 100) % 10;
    int tens = (_highScore / 10) % 10;
    int units = _highScore % 10;
    
    // 绘制最高分数字（在排行榜按钮下方显示）
    digits[hundreds].draw(*screen, Point(260, 170));
    digits[tens].draw(*screen, Point(300, 170));
    digits[units].draw(*screen, Point(340, 170));

    cout << "显示排行榜 - 最高分: " << _highScore << endl;
}

/*

void Game::swipeHandler()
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
            const int SWIPE_THRESHOLD = 50;

            if (distance > SWIPE_THRESHOLD)
            {
                // 检测滑动方向
                Direction newDirection = detectSwipeDirection(startPos, currentPos);

                // 延时
                // std::this_thread::sleep_for(std::chrono::milliseconds(50));

                // 设置蛇的新方向
                _snake->setDirection(newDirection);

                // 重置触摸状态
                touchStarted = false;

                cout << "滑动: " << (int)newDirection << "(1上2下3左4右)" << endl;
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

*/

void Game::touchHandler()
{
    Screen *screen = Screen::getInstance();
    Bitmap start("./images/start.bmp");
    Bitmap pause("./images/pause.bmp");
    Bitmap rank("./images/rank.bmp");
    // 触摸处理逻辑
    Point pos;
    while (true)
    {
        pos = _touch->getPos();
        cout << "触摸位置: (" << pos.x() << ", " << pos.y() << ")" << endl;
        std::this_thread::sleep_for(50ms);

        // 判断按钮
        if (pos.x() >= 660 && pos.x() < 780 && pos.y() >= 190 && pos.y() < 250)
        {
            if (!_gameStart) // 如果游戏未开始，点击开始游戏
            {
                _gameStart = true;
                pause.draw(*screen, Point(660, 190));
                cout << "游戏开始!" << endl;
            }
            else // 如果游戏已开始，点击暂停游戏
            {
                _gameStart = false;
                start.draw(*screen, Point(660, 190));
                cout << "游戏暂停!" << endl;
            }
        }
        else if (pos.x() >= 660 && pos.x() < 780 && pos.y() >= 270 && pos.y() < 330)
        {
            cout << "重新开始游戏" << endl;
            _snake->setSpeed(500); // 重置蛇的速度
            _score = -1;           // 重置分数
            updateScore();         // 更新分数显示
            _gameStart = false;    // 重置游戏状态为暂停
            _gameOver = false;
            // 重置蛇的位置和方向
            delete _snake;
            _snake = new Snake(_map, this);
            drawUI();
            _food->clear();
            _food->generate();
            _food->draw();
        }
        else if (pos.x() >= 660 && pos.x() < 780 && pos.y() >= 360 && pos.y() < 420)
        {
            cout << "查看排行榜" << endl;
            rank.draw(*screen);
            displayRanking(); // 显示排行榜分数
        }

        // 判断点击位置
        else if (pos.x() >= 0 && pos.x() < 200)
        {
            _snake->setDirection(Direction::LEFT);
        }
        else if (pos.x() >= 440 && pos.x() < 640)
        {
            _snake->setDirection(Direction::RIGHT);
        }
        else if (pos.y() >= 0 && pos.y() < 240 && pos.x() >= 200 && pos.x() < 440)
        {
            _snake->setDirection(Direction::UP);
        }
        else if (pos.y() >= 240 && pos.y() < 480 && pos.x() >= 200 && pos.x() < 440)
        {
            _snake->setDirection(Direction::DOWN);
        }
    }
}

void Game::updateScore()
{
    _score++;
    cout << "当前分数: " << _score << endl;

    // 更新分数显示
    Screen *screen = Screen::getInstance();
    Bitmap digits[10] = {
        Bitmap("./images/0.bmp"),
        Bitmap("./images/1.bmp"),
        Bitmap("./images/2.bmp"),
        Bitmap("./images/3.bmp"),
        Bitmap("./images/4.bmp"),
        Bitmap("./images/5.bmp"),
        Bitmap("./images/6.bmp"),
        Bitmap("./images/7.bmp"),
        Bitmap("./images/8.bmp"),
        Bitmap("./images/9.bmp")};

    int hundreds = _score / 100;
    int tens = (_score / 10) % 10;
    int units = _score % 10;

    // 绘制新的分数
    digits[hundreds].draw(*screen, Point(660, 80));
    digits[tens].draw(*screen, Point(700, 80));
    digits[units].draw(*screen, Point(740, 80));
}

void Game::snakeDie()
{
    saveHighScore(_score);
    // 重置游戏状态为暂停
    _gameStart = false;
    _gameOver = true; // 设置游戏结束标志

    Screen *screen = Screen::getInstance();
    Bitmap over("./images/over.bmp");
    over.draw(*screen);
}

void Game::run()
{
    cout << "游戏正在运行" << endl;
    // 处理点击事件
    _touchThread = std::thread(&Game::touchHandler, this);
    _touchThread.detach();

    _food->draw(); // 绘制食物

    while (true)
    {
        if (_gameStart && !_gameOver)
        {
            // 检查蛇是否吃到食物
            if (_food->isAt(_snake->getHeadPosition()))
            {
                cout << "------蛇吃到食物!------" << endl;
                // 得分加一
                updateScore();
                _snake->setSpeed(_snake->speed() - 50);
                _snake->grow();    // 蛇增长
                _food->generate(); // 生成新食物
                _food->draw();     // 绘制新食物
            }
            _snake->move();
            if (!_gameOver) // 只有在游戏未结束时才绘制蛇
            {
                _snake->draw();
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(_snake->speed()));
    }
}
