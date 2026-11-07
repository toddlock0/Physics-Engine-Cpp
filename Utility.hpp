#pragma once

namespace Utility
{

static constexpr int CeilDivide(int numerator, int denominator)
{
    return numerator / denominator + (numerator % denominator != 0);
}

}
