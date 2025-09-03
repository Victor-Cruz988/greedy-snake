#ifndef SNAKE_HPP
#define SNAKE_HPP

#include "map.hpp"
#include "rect.hpp"
#include <deque>

enum Direction
{
    Error,
    UP,
    DOWN,
    LEFT,
    RIGHT
};

class Snake
{
public:
    Snake(Map *map);
    ~Snake();
    void draw();
    void move();
    int speed() const;
    void setSpeed(int speed);
    void setDirection(Direction dir);
    Direction direction() const;
    Point getHeadPosition() const;    // 获取蛇头位置
    void grow();                      // 蛇增长

private:
    Map *_map;
    std::deque<Rect> _deque;
    Direction _direction;
    int _speed;
};

#endif