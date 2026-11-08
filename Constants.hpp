#pragma once

#include <chrono>

#include "Utility.hpp"


inline constexpr long long SECONDS_IN_NS = 1000000000;
inline constexpr double FRAMES_PER_SECOND = 30.0;
inline constexpr double FRAMES_PER_SECOND_INVERTED = 1.0 / FRAMES_PER_SECOND;

inline constexpr std::chrono::duration<double> TICK_DURATION =
    std::chrono::duration<double>(1.0 / FRAMES_PER_SECOND);

inline constexpr double UPDATE_RATE_NS = SECONDS_IN_NS / FRAMES_PER_SECOND;
inline constexpr double SLEEP_TIME_NS = 1.0 / (UPDATE_RATE_NS * 100.0);

inline constexpr float GRAVITY_SCALE_FACTOR = 40.0f;
inline constexpr float GRAVITY_ACCELERATION = -9.81f * GRAVITY_SCALE_FACTOR;

inline constexpr int NUMBER_BALLS = 10;

inline constexpr float MIN_X = 0.0;
inline constexpr float MAX_X = 1200.0;
inline constexpr float MIN_Y = 0.0;
inline constexpr float MAX_Y = 800.0;

inline constexpr int NUMBER_COLLISION_THREADS = 4;
inline constexpr int NUMBER_X_SEARCH_SECTORS = 4;
inline constexpr int NUMBER_Y_SEARCH_SECTORS = 4;

inline constexpr int NUMBER_X_SECTORS_PER_THREAD =
    Utility::CeilDivide(NUMBER_X_SEARCH_SECTORS, NUMBER_COLLISION_THREADS);
inline constexpr int NUMBER_Y_SECTORS_PER_THREAD =
    Utility::CeilDivide(NUMBER_Y_SEARCH_SECTORS, NUMBER_COLLISION_THREADS);

inline constexpr int BALL_MIN_RADIUS = 10;
inline constexpr int BALL_MAX_RADIUS = 40;
inline constexpr float BALL_COMBINED_MAX_RADIUS = BALL_MAX_RADIUS * 2.0f;
inline constexpr float BALL_START_MAX_SPEED = 50.0f;