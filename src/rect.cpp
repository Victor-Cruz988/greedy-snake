#include "rect.hpp"

Rect::Rect(int w, int h) : _w(w), _h(h), _pos(0, 0), _color(0, 0, 0) {}


Rect::Rect(int w, int h, Point pos) : _w(w), _h(h), _pos(pos), _color(0, 0, 0) {}


Rect::Rect(int w, int h, Point pos, Color color) : _w(w), _h(h), _pos(pos), _color(color) {}


void Rect::resize(int w, int h)
{
    _w = w;
    _h = h;
}
void Rect::move(int x, int y)
{
    _pos.move(x, y);
}
void Rect::move(const Point &pos)
{
    _pos = pos;
}
void Rect::setColor(const Color &color)
{
    _color = color;
}

void Rect::draw()
{
    Screen* ps = Screen::getInstance();
    for (int i = 0; i < _h; i++)
    {
        for (int j = 0; j < _w; j++)
        {
            ps->drawPoint(j+_pos.x(), i+_pos.y(), _color.toInt());
        }
    }
}


Point Rect::pos() const 
{
    return this->_pos;
}

int Rect::x() const
{
    return _pos.x();
}

int Rect::y() const
{
    return _pos.y();
}
