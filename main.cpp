#include "Engine.hpp"

#include <raylib.h>

int main()
{
    InitWindow(1200, 800, "Physics Engine");

    Engine engine;
    engine.run();

    CloseWindow();
    return 0;
}
