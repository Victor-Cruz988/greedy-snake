#ifndef FOOD_HPP
#define FOOD_HPP

#include "rect.hpp"
#include "map.hpp"
#include "point.hpp"
#include "color.hpp"
#include <random>

class Food
{
public:
    Food(Map *map);
    ~Food();

    void generate(); // 随机生成食物位置
    void draw();     // 绘制食物
    void clear();    // 清除当前食物
    Point getPosition() const; // 获取食物位置
    bool isAt(const Point& pos) const; // 检查指定位置是否有食物
private:
    Map *_map;
    Rect *_foodRect;
    Color _foodColor;
};

#endif // FOOD_HPP