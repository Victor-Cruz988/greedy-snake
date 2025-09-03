#ifndef BITMAP_HPP
#define BITMAP_HPP

#include "screen.hpp"
#include <string>


class Bitmap
{
public:
    Bitmap(std::string name);
    ~Bitmap();
    void draw(Screen& s);
    void draw(Screen& s, Point pos);
private:
    std::string _name;
    int _fd;
    int _size;
    int _w;
    int _h;
    char *_data;
    int _bpp;
};


#endif