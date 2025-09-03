#include "touch.hpp"
#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <cstdio>  // perror
#include <cstdlib> // exit
#include <linux/input.h>

TouchEvent::TouchEvent()
{
    _fd = open("/dev/input/event0", O_RDWR);
    if (_fd == -1)
    {
        perror("open event0 error");
        exit(1);
    }
}

TouchEvent::~TouchEvent()
{
    close(_fd);
}

Point TouchEvent::getPos()
{
    Point pos;
    struct input_event event;
    bool gotX = false, gotY = false;

    while (true)
    {
        if (read(_fd, &event, sizeof(event)) != sizeof(event))
            continue;

        if (event.type == EV_ABS && event.code == ABS_X)
        {
            pos.setX(event.value);
            gotX = true;
        }
        else if (event.type == EV_ABS && event.code == ABS_Y)
        {
            pos.setY(event.value);
            gotY = true;
        }
        else if (event.type == EV_SYN && event.code == SYN_REPORT)
        {
            if (gotX && gotY)
                break;
        }
    }
    return pos;
}
