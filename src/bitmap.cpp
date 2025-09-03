#include <iostream>
#include <unistd.h>
#include <fcntl.h>
#include "bitmap.hpp"

Bitmap::Bitmap(std::string name)
{
    _fd = open(name.c_str(), O_RDONLY);
    if (_fd == -1)
        throw std::runtime_error("open bmp error");

    char bm[2] = {0};
    read(_fd, bm, 2);
    if (bm[0] != 'B' || bm[1] != 'M')
    {
        close(_fd);
        throw std::runtime_error("this is not a bitmap!");
    }

    lseek(_fd, 0x02, SEEK_SET);
    read(_fd, &_size, 4);

    lseek(_fd, 0x12, SEEK_SET);
    read(_fd, &_w, 4);
    read(_fd, &_h, 4);

    lseek(_fd, 0x1c, SEEK_SET);
    read(_fd, &_bpp, 2);

    int data_size = _size - 54;
    _data = new char[data_size];
    lseek(_fd, 0x36, SEEK_SET);
    read(_fd, _data, data_size);
}

Bitmap::~Bitmap()
{
    if (_data != nullptr)
        delete[] _data;

    close(_fd);
}

void Bitmap::draw(Screen &s)
{
    int bytes_per_pixel = _bpp / 8;
    int line_bytes = _w * bytes_per_pixel;
    int pad_bytes = (4 - (line_bytes % 4)) % 4; // 4字节对齐的填充

    char *p = _data;

    for (int h = 0; h < _h; h++)
    {
        for (int w = 0; w < _w; w++)
        {
            char b = *(p++);
            char g = *(p++);
            char r = *(p++);
            // char a = (_bpp == 32) ? *(p++) : 255;

            Color color(r, g, b);
            Point pos(w, _h - 1 - h);
            s.drawPoint(pos, color);
        }
        p += pad_bytes;
    }
}

void Bitmap::draw(Screen &s, Point pos)
{
    int bytes_per_pixel = _bpp / 8;
    int line_bytes = _w * bytes_per_pixel;
    int pad_bytes = (4 - (line_bytes % 4)) % 4; // 4字节对齐的填充

    char *p = _data;

    for (int h = 0; h < _h; h++)
    {
        for (int w = 0; w < _w; w++)
        {
            char b = *(p++);
            char g = *(p++);
            char r = *(p++);
            // char a = (_bpp == 32) ? *(p++) : 255;

            Color color(r, g, b);
            Point draw_pos(pos.x() + w, pos.y() + _h - 1 - h);
            s.drawPoint(draw_pos, color);
        }
        p += pad_bytes;
    }
}
