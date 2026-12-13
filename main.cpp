#include "Engine.hpp"

#include <raylib.h>

#include "Constants.hpp"


int main()
{
    InitWindow(MAX_X, MAX_Y, "Physics Engine");

    Engine engine;
    engine.run();

    CloseWindow();
    return 0;
}
