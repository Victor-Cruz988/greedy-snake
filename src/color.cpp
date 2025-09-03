#include "color.hpp"

Color::Color(int r, int g, int b)
{
    setColor(r, g, b);
}

void Color::setColor(int r, int g, int b)
{
    _r = r;
    _g = g;
    _b = b;
}

int Color::toInt() const
{
    int value = _r << 16 | _g << 8 | _b;
    return value;
}
