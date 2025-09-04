#include "snake.hpp"
#include "bitmap.hpp"
#include "game.hpp"
#include <stdexcept>
// #include <iostream>
// #include <thread>
using namespace std;

Snake::Snake(Map *map, Game *game) : _map(map), _game(game), _direction(Direction::RIGHT), _speed(500)
{
    _deque.emplace_front(_map->cell_size(), _map->cell_size(), _map->cell_position(3, 5), Color(255, 0, 0));
    _deque.emplace_back(_map->cell_size(), _map->cell_size(), _map->cell_position(3, 4), Color(255, 255, 0));
    _deque.emplace_back(_map->cell_size(), _map->cell_size(), _map->cell_position(3, 3), Color(255, 255, 0));
}
Snake::~Snake()
{
    _deque.clear();
    _game = nullptr;
    _map = nullptr;
}
void Snake::draw()
{
    for (int i = 0; i < _deque.size(); i++)
    {
        _deque.at(i).draw();
    }
}

void Snake::move()
{
    Point tail_pos = _deque.back().pos();

    for (int i = _deque.size() - 1; i > 0; i--)
    {
        _deque[i].move(_deque[i - 1].pos());
    }
    int size = _map->cell_size() + _map->gap_size();
    if (_direction == Direction::RIGHT && _deque[0].x() < (_map->cell_size() + _map->gap_size()) * (_map->cols() - 1))
    {
        _deque[0].move(_deque[0].x() + size, _deque[0].y());
        Rect(_map->cell_size(), _map->cell_size(), tail_pos, _map->cell_color()).draw();
    }
    else if (_direction == Direction::LEFT && _deque[0].x() > 0)
    {
        _deque[0].move(_deque[0].x() - size, _deque[0].y());
        Rect(_map->cell_size(), _map->cell_size(), tail_pos, _map->cell_color()).draw();
    }
    else if (_direction == Direction::UP && _deque[0].y() > 0)
    {
        _deque[0].move(_deque[0].x(), _deque[0].y() - size);
        Rect(_map->cell_size(), _map->cell_size(), tail_pos, _map->cell_color()).draw();
    }
    else if (_direction == Direction::DOWN && _deque[0].y() < (_map->cell_size() + _map->gap_size()) * (_map->rows() - 1))
    {
        _deque[0].move(_deque[0].x(), _deque[0].y() + size);
        Rect(_map->cell_size(), _map->cell_size(), tail_pos, _map->cell_color()).draw();
    }
    else
    {
        _game->snakeDie();
    }
}

int Snake::speed() const
{
    return _speed;
}

void Snake::setSpeed(int speed)
{
    _speed = speed;
}

void Snake::setDirection(Direction dir)
{
    if ((_direction == Direction::UP && dir == Direction::DOWN) ||
        (_direction == Direction::DOWN && dir == Direction::UP) ||
        (_direction == Direction::LEFT && dir == Direction::RIGHT) ||
        (_direction == Direction::RIGHT && dir == Direction::LEFT))
    {
        return; // 忽略反向指令
    }

    _direction = dir;
}

Direction Snake::direction() const
{
    return _direction;
}

Point Snake::getHeadPosition() const
{
    return _deque.front().pos();
}

void Snake::grow()
{
    _deque.emplace_back(_map->cell_size(), _map->cell_size(), Point(_deque.back().pos()), Color(255, 255, 0));
}
