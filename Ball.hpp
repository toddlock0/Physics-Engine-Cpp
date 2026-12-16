#pragma once

#include "Collision.hpp"

#include <raylib.h>

class Ball
{
public:
    explicit Ball(int index);
    Ball(int index, double positionX, double positionY, double velocityX,
         double velocityY, double radius);

    void Move(double time);
    void ApplyGravity();
    void ApplyGravityField(const Vector2& mousePosition);
    void ApplyWallBounce(CollisionType collisionType);
    void ApplyBallBounce(Ball& other);
    void ApplyMouseFlick(double mousePositionX, double mousePositionY);
    void ApplyPop(const int centerSectorX, const int centerSectorY);
    void SeparateFrom(Ball& other);
    void ClampInsideWalls();

    double EuclideanDistance(double x, double y) const;

    bool SimpleCollides(const Ball& other) const;
    FutureCollision FutureCollides(const Ball& other, const double tickTimeRemaining) const;
    FutureCollision WallCollides(const double tickTimeRemaining) const;

    int index() const;
    double positionX() const;
    double positionY() const;
    double velocityX() const;
    double velocityY() const;
    double angularVelocity() const;
    double angle() const;
    double radius() const;
    double mass() const;
    double inertia() const;
    Color color() const;

private:
    int mIndex;
    double mPositionX;
    double mPositionY;
    double mVelocityX;
    double mVelocityY;
    double mAngularVelocity;
    double mAngle;
    double mRadius;
    double mMass;
    double mInertia;
    Color mColor;
};
