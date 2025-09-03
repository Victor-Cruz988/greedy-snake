#include "game.hpp"
#include "touch.hpp"
#include "point.hpp"
#include <iostream>
using namespace std;



int main(int argc, char const *argv[])
{
    Game game;
    game.run();
    // TouchEvent touch;
    // while(true)
    // {
    //     Point pos = touch.getPos();
    //     cout << "触摸位置: (" << pos.x() << ", " << pos.y() << ")" << endl;
    // }

    return 0;
}
