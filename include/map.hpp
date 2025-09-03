#ifndef MAP_HPP
#define MAP_HPP

#include "color.hpp"
#include "rect.hpp"

class Map
{
public:
    Map();
    ~Map();
    void draw();

    int rows() const;
    int cols() const;
    int cell_size() const ;
    int gap_size() const ;
    Point cell_position(int row, int col) const ;
    Color cell_color() const;
private:
    int _rows;
    int _cols;
    int _cell_size;
    int _gap_size;
    Color _cell_color;
    Rect *_cells;
};


#endif