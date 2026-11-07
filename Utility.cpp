#include "Utility.hpp"

#include <chrono>
#include <thread>

void Utility::sleep(int milliseconds)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}
