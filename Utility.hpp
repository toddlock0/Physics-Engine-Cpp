#pragma once

#include <random>

namespace Utility
{

static constexpr int CeilDivide(int numerator, int denominator)
{
    return numerator / denominator + (numerator % denominator != 0);
}

inline double RandomDouble(double minimum, double maximum)
{
    static thread_local std::mt19937 generator(std::random_device{}());
    std::uniform_real_distribution<double> distribution(minimum, maximum);
    return distribution(generator);
    
}

}
