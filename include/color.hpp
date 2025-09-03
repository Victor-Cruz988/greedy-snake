#ifndef COLOR_HPP
#define COLOR_HPP


class Color
{
public:
    Color() = default;
    Color(int r, int g, int b);
    void setColor(int r, int g, int b);
    int toInt() const;
private:
    int _r;
    int _g;
    int _b;
};



#endif