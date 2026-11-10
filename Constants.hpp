#pragma once

#include <chrono>

#include "Utility.hpp"


inline constexpr long long SECOND_IN_NS = 1000000000;
inline constexpr double FRAMES_PER_SECOND = 60.0;
inline constexpr double TICK_DURATION_S = 1.0 / FRAMES_PER_SECOND;

inline constexpr std::chrono::duration<double> TICK_DURATION =
    std::chrono::duration<double>(1.0 / FRAMES_PER_SECOND);

inline constexpr double UPDATE_RATE_NS = SECOND_IN_NS / FRAMES_PER_SECOND;
inline constexpr double SLEEP_TIME_NS = 1.0 / (UPDATE_RATE_NS * 100.0);

inline constexpr double GRAVITY_SCALE_FACTOR = 40.0;
inline constexpr double GRAVITY_ACCELERATION = -9.81 * GRAVITY_SCALE_FACTOR;

inline constexpr int NUMBER_BALLS = 100;

inline constexpr double MIN_X = 0.0;
inline constexpr double MAX_X = 1200.0;
inline constexpr double MIN_Y = 0.0;
inline constexpr double MAX_Y = 800.0;

inline constexpr int NUMBER_COLLISION_THREADS = 4;
inline constexpr int NUMBER_X_SEARCH_SECTORS = 4;
inline constexpr int NUMBER_Y_SEARCH_SECTORS = 4;

inline constexpr int NUMBER_X_SECTORS_PER_THREAD =
    Utility::CeilDivide(NUMBER_X_SEARCH_SECTORS, NUMBER_COLLISION_THREADS);
inline constexpr int NUMBER_Y_SECTORS_PER_THREAD =
    Utility::CeilDivide(NUMBER_Y_SEARCH_SECTORS, NUMBER_COLLISION_THREADS);

inline constexpr double BALL_MIN_RADIUS = 10.0;
inline constexpr double BALL_MAX_RADIUS = 40.0;
inline constexpr double BALL_COMBINED_MAX_RADIUS = BALL_MAX_RADIUS * 2.0;
inline constexpr double BALL_START_MAX_SPEED = 50.0;