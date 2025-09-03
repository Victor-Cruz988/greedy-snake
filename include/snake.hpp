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
    void setDirection(Direction dir);
    Direction direction() const;

private:
    Map *_map;
    std::deque<Rect> _deque;
    Direction _direction;
    int _speed;
};

#endif