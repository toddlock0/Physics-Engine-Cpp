#pragma once

#include "Ball.hpp"
#include "Config.hpp"

#include <vector>

class Engine
{
public:
    Engine();
    void run() const;
private:
    Config mConfig;
    std::vector<Ball> mBalls;
};
