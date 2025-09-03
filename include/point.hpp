#ifndef POINT_H
#define POINT_H

// Point类的声明
class Point
{
public:
    Point() = default;
    Point(int x, int y);
    void setX(int x); 
    int getX() const;
    int x() const;

    void setY(int y);
    int getY() const;
    int y() const;

    void move(int x, int y);
    
private:
    int _x;
    int _y;
};


#endif