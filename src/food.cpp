#include "food.hpp"
#include "map.hpp"
#include "screen.hpp"

Food::Food(Map *map) : _map(map), _foodRect(nullptr), _foodColor(0, 255, 0)
{
    generate();
}

Food::~Food()
{
    if (_foodRect)
        delete _foodRect;
}

void Food::generate()
{
    // 清除旧的食物
    if (_foodRect)
    {
        clear();
        delete _foodRect;
    }

    // 生成新的随机位置
    int row = rand() % _map->rows();
    int col = rand() % _map->cols();
    Point newPos = _map->cell_position(row, col);

    // 创建新的食物矩形
    _foodRect = new Rect(_map->cell_size(), _map->cell_size(), newPos, _foodColor);
}

void Food::draw()
{
    if (_foodRect)
    {
        _foodRect->draw();
    }
}

void Food::clear()
{
    if (_foodRect)
    {
        // 用地图背景色覆盖食物位置
        Rect clearRect(_map->cell_size(), _map->cell_size(), _foodRect->pos(), _map->cell_color());
        clearRect.draw();
    }
}

Point Food::getPosition() const
{
    if (_foodRect)
        return _foodRect->pos();
    return Point(0, 0);
}

bool Food::isAt(const Point &pos) const
{
    if (!_foodRect)
        return false;

    Point foodPos = _foodRect->pos();
    return (foodPos.x() == pos.x() && foodPos.y() == pos.y());
}
