#pragma once

#include "Ball.hpp"

#include <vector>

class Engine
{
public:
    void run() const;

private:
    std::vector<Ball> mBalls;
};
