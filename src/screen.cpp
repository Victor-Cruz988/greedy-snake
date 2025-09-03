#include "screen.hpp"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <stdio.h>
#include <iostream>
#include <cstring>
using namespace std;


Screen* Screen::getInstance()
{
    static Screen s("/dev/fb0");
    return &s;
}

Screen::Screen(const char* devname): _name(devname)
{
    // 打开
    _fd = ::open(devname, O_RDWR);
    if (_fd == -1)
    {
        perror("open fb0 error");
        exit(1);
    }
    // 映射
    _w = 800;
    _h = 480;
    _bpp = 32;
    _addr = (int *)::mmap(NULL, _w * _h * _bpp / 8, PROT_READ | PROT_WRITE, MAP_SHARED, _fd, 0);
    if (_addr == MAP_FAILED)
    {
        perror("mmap error");
        exit(1);
    }
    cout << "screen init success!" << endl;
}



Screen::~Screen()
{
    // 解除
    munmap(_addr, _w * _h * _bpp / 8);
    // 关闭
    ::close(_fd);
    cout << "~Screen()" << endl;
}
void Screen::drawPoint(int x, int y, int color)
{
    // 画点
    if (x >= 0 and x < _w and y >= 0 and y < _h)
    {
        *(_addr + _w*y + x) = color;
    }
}
void Screen::drawPoint(const Point &pos, const Color &color)
{
    drawPoint(pos.x(), pos.y(), color.toInt());
}


void Screen::clear()
{
    // 清屏
    memset(_addr, 0, _w * _h * _bpp / 8);
}