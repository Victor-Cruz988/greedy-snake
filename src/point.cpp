#include "point.hpp"

Point::Point(int x, int y)
{
    _x = x;
    _y = y;
}


void Point::setX(int x)
{
    _x = x;
}

int Point::getX() const
{
    return _x;
}

int Point::x() const
{
    return _x;
}

void Point::setY(int y)
{
    _y = y;
}

int Point::getY() const
{
    return _y;
}
int Point::y() const
{
    return _y;
}
void Point::move(int x, int y)
{
    _x = x;
    _y = y;
}
