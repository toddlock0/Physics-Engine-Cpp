#pragma once

#include <cmath>
#include <raylib.h>

#include <random>

namespace Utility
{

static constexpr int CeilDivide(int numerator, int denominator)
{
    return numerator / denominator + (numerator % denominator != 0);
}

inline double AngleHorizon(const double x1, const double y1, const double x2, const double y2)
{
    return std::atan2(y2 - y1, x2 - x1);
}

inline double RandomDouble(double minimum, double maximum)
{
    static thread_local std::mt19937 generator(std::random_device{}());
    std::uniform_real_distribution<double> distribution(minimum, maximum);
    return distribution(generator);
    
}

inline Color RandomColor()
{
    switch (GetRandomValue(0, 15))
    {
    case 0: return RED;
    case 1: return MAROON;
    case 2: return GREEN;
    case 3: return LIME;
    case 4: return DARKGREEN;
    case 5: return SKYBLUE;
    case 6: return BLUE;
    case 7: return DARKBLUE;
    case 8: return PURPLE;
    case 9: return VIOLET;
    case 10: return DARKPURPLE;
    case 11: return YELLOW;
    case 12: return GOLD;
    case 13: return ORANGE;
    case 14: return PINK;
    default: return MAGENTA;
    }
}

}
