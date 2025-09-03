#ifndef RECT_HPP
#define RECT_HPP

#include "point.hpp"
#include "color.hpp"
#include "screen.hpp"

class Rect 
{
public:
    Rect() = default;
    Rect(int w, int h);
    Rect(int w, int h, Point pos);
    Rect(int w, int h, Point pos, Color color);
    
    void resize(int w, int h);
    void move(int x, int y);
    void move(const Point& pos);
    void setColor(const Color& color);
    void draw();

    Point pos() const ;
    int x() const;
    int y() const;
private:
    Point _pos;
    Color _color;
    int _w;
    int _h;
};


#endif