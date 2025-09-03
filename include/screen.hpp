#ifndef SCREEN_HPP
#define SCREEN_HPP

#include "point.hpp"
#include "color.hpp"

class Screen
{
public:
    // 静态成员函数
    static Screen* getInstance();

    ~Screen();                   // 析构函数
    void drawPoint(int x, int y, int color);
    void drawPoint(const Point& pos, const Color& color);
    void clear();

private:
    Screen(const char* devname); // 构造函数
    Screen(const Screen& rhs) = delete;  // 删除拷贝
    Screen& operator=(const Screen& ) = delete;

private:
    const char* _name;
    int _w;
    int _h;
    int _bpp; // 位深
    int _fd;
    int* _addr;
};

#endif