#ifndef TOUCH_HPP
#define TOUCH_HPP

#include "point.hpp"

class TouchEvent
{
public:
    TouchEvent(); // /dev/input/event0
    ~TouchEvent();
    Point getPos();
private:
    int _fd;
};

#endif