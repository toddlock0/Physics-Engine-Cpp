#pragma once

#include <chrono>

#include "Utility.hpp"


inline constexpr long long SECOND_IN_NS = 1000000000;
inline constexpr double FRAMES_PER_SECOND = 120.0;
inline constexpr double TICK_DURATION_S = 1.0 / FRAMES_PER_SECOND;

inline constexpr std::chrono::duration<double> TICK_DURATION =
    std::chrono::duration<double>(1.0 / FRAMES_PER_SECOND);

inline constexpr double UPDATE_RATE_NS = SECOND_IN_NS / FRAMES_PER_SECOND;
inline constexpr double SLEEP_TIME_NS = 1.0 / (UPDATE_RATE_NS * 100.0);

inline constexpr double GRAVITY_SCALE_FACTOR = 40.0;
inline constexpr double GRAVITY_ACCELERATION = -9.81 * GRAVITY_SCALE_FACTOR;

inline constexpr int NUMBER_BALLS = 100;

inline constexpr double MIN_X = 0.0;
inline constexpr double MAX_X = 1920.0;
inline constexpr double MIN_Y = 0.0;
inline constexpr double MAX_Y = 1080.0;

inline constexpr double BALL_DENSITY = 1000.0;

inline constexpr double BALL_MIN_RADIUS = 10.0;
inline constexpr double BALL_MAX_RADIUS = 40.0;
inline constexpr double BALL_COMBINED_MAX_RADIUS = BALL_MAX_RADIUS * 2.0;
inline constexpr double BALL_START_MAX_VELOCITY = 50.0;
inline constexpr double BALL_START_MAX_ANGULAR_VELOCITY = 5.0;

inline constexpr double WALL_RESTITUTION = 0.8;
inline constexpr double MU_STATIC = 0.6;
inline constexpr double MU_KINETIC = 0.4;
inline constexpr double ANGULAR_DAMPING = 0.5;

inline constexpr double RESTING_SPEED = 2.0 * std::abs(GRAVITY_ACCELERATION) / FRAMES_PER_SECOND;

inline constexpr double CLICK_IMPULSE_N = 100000000000;

inline constexpr int NUMBER_X_SEARCH_SECTORS = Utility::CeilDivide(MAX_X, BALL_MAX_RADIUS);
inline constexpr int NUMBER_Y_SEARCH_SECTORS = Utility::CeilDivide(MAX_Y, BALL_MAX_RADIUS);

inline constexpr double SECTOR_SIZE_X = BALL_MAX_RADIUS;
inline constexpr double SECTOR_SIZE_Y = BALL_MAX_RADIUS;

inline constexpr double CLICK_GRAVITY_SPRING_CONSTANT = 100000000.0;
inline constexpr double PI_DOUBLE = 3.14159265358979323846;

inline constexpr int POP_COLLISION_COUNT = (NUMBER_BALLS * 20) + 1000;
inline constexpr double POP_VELOCITY_DELTA = 700.0;