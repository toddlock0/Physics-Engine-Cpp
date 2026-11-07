#include "Engine.hpp"
#include "Utility.hpp"

#include <iostream>

Engine::Engine()
    : mConfig("config.json")
{
}

void Engine::run() const
{
    std::cout << "Hello, world!" << std::endl;
    int i = 0;
    while (true)
    {
        std::cout << "Running... " << i++ << std::endl;
        Utility::sleep(100);
    }
}
