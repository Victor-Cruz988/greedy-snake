#include "map.hpp"

Map::Map(): _rows(30),_cols(40), _cell_size(15), _gap_size(1), _cell_color(200,200,200)
{
    _cells = new Rect[_rows*_cols];
    for (int i = 0; i < _rows; i++)
    {
        for (int j = 0; j < _cols; j++)
        {
            _cells[i * _cols + j].move(j * (_cell_size + _gap_size), i * (_cell_size + _gap_size));
            _cells[i * _cols + j].resize(_cell_size, _cell_size);
            _cells[i * _cols + j].setColor(_cell_color);
        }
    }
}
Map::~Map()
{
    delete [] _cells;
}
void Map::draw()
{
    for (int i = 0; i < _rows; i++)
    {
        for (int j = 0; j < _cols; j++)
        {
            _cells[i * _cols + j].draw();
        }
    }
}

int Map::rows() const
{
    return _rows;
}

int Map::cols() const
{
    return _cols;
}

int Map::cell_size() const
{
    return this->_cell_size;
}

int Map::gap_size() const
{
    return this->_gap_size;
}

Point Map::cell_position(int row, int col) const
{
    return _cells[row * _cols + col].pos();
}

Color Map::cell_color() const
{
    return _cell_color;
}
