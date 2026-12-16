#include "Constants.hpp"
#include "Ball.hpp"

#include <cmath>
#include <limits>

Ball::Ball(int index)
    : mIndex(index),
      mPositionX(Utility::RandomDouble(MIN_X + BALL_MAX_RADIUS, MAX_X - BALL_MAX_RADIUS)),
      mPositionY(Utility::RandomDouble(MIN_Y + BALL_MAX_RADIUS, MAX_Y - BALL_MAX_RADIUS)),
      mVelocityX(Utility::RandomDouble(-BALL_START_MAX_VELOCITY, BALL_START_MAX_VELOCITY)),
      mVelocityY(Utility::RandomDouble(-BALL_START_MAX_VELOCITY, BALL_START_MAX_VELOCITY)),
      mAngularVelocity(Utility::RandomDouble(-BALL_START_MAX_ANGULAR_VELOCITY, BALL_START_MAX_ANGULAR_VELOCITY)),
      mAngle(Utility::RandomDouble(0.0, 2.0 * PI_DOUBLE)),
      mRadius(Utility::RandomDouble(BALL_MIN_RADIUS, BALL_MAX_RADIUS)),
      mMass(BALL_DENSITY * (4.0 / 3.0) * PI_DOUBLE * std::pow(mRadius, 3)),
      mInertia((2.0 / 5.0) * mMass * mRadius * mRadius),
      mColor(Utility::RandomColor())
{
}

Ball::Ball(int index, double positionX, double positionY, double velocityX,
           double velocityY, double radius)
    : mIndex(index),
      mPositionX(positionX),
      mPositionY(positionY),
      mVelocityX(velocityX),
      mVelocityY(velocityY),
      mAngularVelocity(Utility::RandomDouble(-BALL_START_MAX_ANGULAR_VELOCITY, BALL_START_MAX_ANGULAR_VELOCITY)),
      mAngle(Utility::RandomDouble(0.0, 2.0 * PI_DOUBLE)),
      mRadius(radius),
      mMass(BALL_DENSITY * (4.0 / 3.0) * PI_DOUBLE * std::pow(mRadius, 3)),
      mInertia((2.0 / 5.0) * mMass * mRadius * mRadius),
      mColor(Utility::RandomColor())
{
}

void Ball::Move(double time)
{
    mPositionX += mVelocityX * time;
    mPositionY += mVelocityY * time;
    mAngle += mAngularVelocity * time;
}

// Position correction: if this ball overlaps other, push both apart along the line between
// their centers. Only positions change, never velocities. The lighter ball moves more.
void Ball::SeparateFrom(Ball& other)
{
    const double dx = mPositionX - other.mPositionX;
    const double dy = mPositionY - other.mPositionY;
    const double distance = std::hypot(dx, dy);
    const double overlap = mRadius + other.mRadius - distance;
    if (overlap <= POSITION_SLOP || distance == 0.0)
    {
        return;
    }

    const double push = POSITION_CORRECTION_FRACTION * (overlap - POSITION_SLOP);
    const double inverseMass = 1.0 / mMass;
    const double otherInverseMass = 1.0 / other.mMass;
    const double share = inverseMass / (inverseMass + otherInverseMass);
    const double otherShare = otherInverseMass / (inverseMass + otherInverseMass);
    const double nx = dx / distance;
    const double ny = dy / distance;

    mPositionX += nx * push * share;
    mPositionY += ny * push * share;
    other.mPositionX -= nx * push * otherShare;
    other.mPositionY -= ny * push * otherShare;
}

// Position correction: put the ball back inside the walls if it has drifted past one
void Ball::ClampInsideWalls()
{
    if (mPositionX < MIN_X + mRadius) mPositionX = MIN_X + mRadius;
    if (mPositionX > MAX_X - mRadius) mPositionX = MAX_X - mRadius;
    if (mPositionY < MIN_Y + mRadius) mPositionY = MIN_Y + mRadius;
    if (mPositionY > MAX_Y - mRadius) mPositionY = MAX_Y - mRadius;
}

void Ball::ApplyGravity()
{
    if (GRAVITY_ENABLED)
    {
        mVelocityY += GRAVITY_ACCELERATION / FRAMES_PER_SECOND;
    }
    mAngularVelocity *= (1.0 - ANGULAR_DAMPING / FRAMES_PER_SECOND);
}

void Ball::ApplyGravityField(const Vector2& mousePosition)
{
    const double distance = EuclideanDistance(mousePosition.x, mousePosition.y);
    const double ballMass = mass();
    const double force = ((CLICK_GRAVITY_SPRING_CONSTANT * distance) / ballMass);
    const double angle_radians = Utility::AngleHorizon(mPositionX, mPositionY, mousePosition.x, mousePosition.y);
    const double force_x = force * std::cos(angle_radians);
    const double force_y = force * std::sin(angle_radians);

    mVelocityX += force_x / FRAMES_PER_SECOND;
    mVelocityY += force_y / FRAMES_PER_SECOND;
}

void Ball::ApplyWallBounce(CollisionType collisionType)
{
    double nx = 0.0;
    double ny = 0.0;
    double tx = 0.0;
    double ty = 0.0;

    if (collisionType == CollisionType::BallToWallX)
    {
        // It's colliding with the left wall
        if (mPositionX < (MIN_X + MAX_X) / 2.0)
        {
            nx = 1.0;
            ny = 0.0;
            tx = 0.0;
            ty = 1.0;
        }
        // It's colliding with the right wall
        else
        {
            nx = -1.0;
            ny = 0.0;
            tx = 0.0;
            ty = -1.0;
        }
    }
    else if (collisionType == CollisionType::BallToWallY)
    {
        // It's colliding with the bottom wall
        if (mPositionY < (MIN_Y + MAX_Y) / 2.0)
        {
            nx = 0.0;
            ny = 1.0;
            tx = -1.0;
            ty = 0.0;
        }
        // It's colliding with the top wall
        else
        {
            nx = 0.0;
            ny = -1.0;
            tx = 1.0;
            ty = 0.0;
        }
    }

    const double ballMass = mass();
    const double ballInertia = inertia();

    const double vn = mVelocityX * nx + mVelocityY * ny;
    if (vn >= 0.0)
    {
        return;
    }

    const double vt = (mVelocityX * tx + mVelocityY * ty) - mAngularVelocity * mRadius;
    const double restitution = (-vn < RESTING_SPEED) ? 0.0 : WALL_RESTITUTION;
    const double jn = -(1.0 + restitution) * vn * ballMass;

    const double kt = 1.0 / ballMass + (mRadius * mRadius) / ballInertia;
    double jt = -vt / kt;   // the impulse that would make vt exactly zero

    const double maxFriction = MU_STATIC * std::abs(jn);
    if (std::abs(jt) > maxFriction)
    {
        jt = -MU_KINETIC * jn * (vt > 0.0 ? 1.0 : -1.0);
    }

    mVelocityX += (jn * nx + jt * tx) / ballMass;
    mVelocityY += (jn * ny + jt * ty) / ballMass;
    mAngularVelocity -= (jt * mRadius) / ballInertia;

}

void Ball::ApplyBallBounce(Ball& other)
{
    const double positionDifferenceX = mPositionX - other.mPositionX;
    const double positionDifferenceY = mPositionY - other.mPositionY;
    const double distance = EuclideanDistance(other.mPositionX, other.mPositionY);
    if (distance == 0.0)
    {
        return;
    }

    const double relativeVelocityX = mVelocityX - other.mVelocityX;
    const double relativeVelocityY = mVelocityY - other.mVelocityY;
    const double velocityComponentPerpendicularToTangent =
        (relativeVelocityX * positionDifferenceX
         + relativeVelocityY * positionDifferenceY) / distance;
    if (velocityComponentPerpendicularToTangent >= 0.0)
    {
        return;   // already separating
    }

    const double ballMass = mass();
    const double otherMass = other.mass();

    // n = normalizedPositionDifference (from other to this)
    const double nx = positionDifferenceX / distance;
    const double ny = positionDifferenceY / distance;
    // t = n rotated 90° counter-clockwise
    const double tx = -ny;
    const double ty = nx;

    const double relVx = mVelocityX - other.mVelocityX;
    const double relVy = mVelocityY - other.mVelocityY;

    const double vn = relVx * nx + relVy * ny;               // closing speed (negative = approaching)
    const double vt = relVx * tx + relVy * ty
                    - mAngularVelocity * mRadius
                    - other.mAngularVelocity * other.mRadius;  // sliding speed at contact

    const double jn = -(1.0 + BALL_RESTITUTION) * vn / (1.0 / ballMass + 1.0 / otherMass);

    const double kt = 1.0 / ballMass + 1.0 / otherMass
                + (mRadius * mRadius) / mInertia
                + (other.mRadius * other.mRadius) / other.inertia();

    double jt = -vt / kt;                          // the impulse that would stop the sliding
    if (std::abs(jt) > MU_STATIC * jn)             // more than static friction can give?
    {
        jt = -MU_KINETIC * jn * (vt > 0.0 ? 1.0 : -1.0);   // slide, at kinetic friction
    }

    mVelocityX       += (jn * nx + jt * tx) / ballMass;
    mVelocityY       += (jn * ny + jt * ty) / ballMass;
    other.mVelocityX -= (jn * nx + jt * tx) / otherMass;
    other.mVelocityY -= (jn * ny + jt * ty) / otherMass;

    // Change in angular velocity: (lever arm × friction impulse) / inertia
    mAngularVelocity       -= (mRadius * jt) / mInertia;
    other.mAngularVelocity -= (other.mRadius * jt) / other.inertia();
}

void Ball::ApplyMouseFlick(double mousePositionX, double mousePositionY)
{
    const double differenceX = mPositionX - mousePositionX;
    const double differenceY = mPositionY - mousePositionY;
    const double distance = std::hypot(differenceX, differenceY);

    if (distance == 0.0)
    {
        return;
    }

    const double ballMass = mass();

    const double directionX = differenceX / distance;
    const double directionY = differenceY / distance;

    const double impulse = CLICK_IMPULSE_N;
    mVelocityX += (impulse * directionX) / ballMass;
    mVelocityY += (impulse * directionY) / ballMass;
}

void Ball::ApplyPop(const int centerSectorX, const int centerSectorY)
{
    double popCenterX = (centerSectorX * BALL_MAX_RADIUS) + (BALL_MAX_RADIUS * 0.5);
    double popCenterY = (centerSectorY * BALL_MAX_RADIUS) + (BALL_MAX_RADIUS * 0.5);

    double dx = mPositionX - popCenterX;
    double dy = mPositionY - popCenterY;

    // dx, dy are already the offset from the pop center, so take their length directly
    const double distance = std::hypot(dx, dy);

    if (distance == 0.0)
    {
        const double angle = Utility::RandomDouble(0.0, 2.0 * PI_DOUBLE);
        dx = std::cos(angle);
        dy = std::sin(angle);
    }
    else
    {
        dx /= distance;
        dy /= distance;
    }

    mVelocityX += POP_VELOCITY_DELTA * dx;
    mVelocityY += POP_VELOCITY_DELTA * dy;
}

double Ball::EuclideanDistance(const double x, const double y) const
{
    const double positionDifferenceX = mPositionX - x;
    const double positionDifferenceY = mPositionY - y;
    return std::hypot(positionDifferenceX, positionDifferenceY);
}

bool Ball::SimpleCollides(const Ball& other) const
{
    const double dx = mPositionX - other.mPositionX;
    const double dy = mPositionY - other.mPositionY;
    const double distanceSquared = dx * dx + dy * dy;
    const double radiusSum = mRadius + other.mRadius;
    return distanceSquared <= radiusSum * radiusSum;
}

FutureCollision Ball::FutureCollides(const Ball& other, const double tickTimeRemaining) const
{
    const double relativePositionX = mPositionX - other.mPositionX;
    const double relativePositionY = mPositionY - other.mPositionY;
    const double relativeVelocityX = mVelocityX - other.mVelocityX;
    const double relativeVelocityY = mVelocityY - other.mVelocityY;
    const double combinedRadii = mRadius + other.mRadius;

    const double a = relativeVelocityX * relativeVelocityX
        + relativeVelocityY * relativeVelocityY;
    if (a == 0.0)
    {
        return FutureCollision(std::numeric_limits<double>::max(), CollisionType::None, -1, -1);
    }

    const double b = 2.0 * (relativePositionX * relativeVelocityX
                            + relativePositionY * relativeVelocityY);
    const double c = relativePositionX * relativePositionX
                     + relativePositionY * relativePositionY
                     - combinedRadii * combinedRadii;

    // Already touching or overlapping: decide right now instead of solving the quadratic
    if (c <= 0.0)
    {
        // Closing speed along the normal is about -b / (2 * combinedRadii). Collide only if they
        // close faster than MIN_APPROACH_SPEED; slower contacts are handled by position correction
        if (b < -2.0 * combinedRadii * MIN_APPROACH_SPEED)
        {
            return FutureCollision(0.0, CollisionType::BallToBall, mIndex, other.mIndex);
        }
        return FutureCollision(std::numeric_limits<double>::max(), CollisionType::None, -1, -1);
    }

    const double discriminant = b * b - 4.0 * a * c;
    if (discriminant < 0.0)
    {
        return FutureCollision(std::numeric_limits<double>::max(), CollisionType::None, -1, -1);
    }

    const double collisionTime = (-b - std::sqrt(discriminant)) / (2.0 * a);
    if ((collisionTime < 0.0) || (collisionTime > tickTimeRemaining))
    {
        return FutureCollision(std::numeric_limits<double>::max(), CollisionType::None, -1, -1);
    }

    return FutureCollision(collisionTime, CollisionType::BallToBall, mIndex, other.mIndex);
}

FutureCollision Ball::WallCollides(const double tickTimeRemaining) const
{
    const double dx = mVelocityX * tickTimeRemaining;
    const double dy = mVelocityY * tickTimeRemaining;
    const double newPositionX = mPositionX + dx;
    const double newPositionY = mPositionY + dy;

    FutureCollision earliestCollision = FutureCollision(std::numeric_limits<double>::max(), CollisionType::None, -1, -1);

    if (newPositionX - mRadius < MIN_X)
    {
        const double collisionTime = std::max(0.0, (MIN_X + mRadius - mPositionX) / mVelocityX);
        if ((0 <= collisionTime) && (collisionTime <= tickTimeRemaining) && (collisionTime < earliestCollision.mTime))
        {
            earliestCollision = FutureCollision(collisionTime, CollisionType::BallToWallX, mIndex, -1);
        }
    }
    else if (newPositionX + mRadius > MAX_X)
    {
        const double collisionTime = std::max(0.0, (MAX_X - mPositionX - mRadius) / mVelocityX);
        if ((0 <= collisionTime) && (collisionTime <= tickTimeRemaining) && (collisionTime < earliestCollision.mTime))
        {
            earliestCollision = FutureCollision(collisionTime, CollisionType::BallToWallX, mIndex, -1);
        }
    }
    if (newPositionY - mRadius < MIN_Y)
    {
        const double collisionTime = std::max(0.0, (MIN_Y + mRadius - mPositionY) / mVelocityY);
        if ((0 <= collisionTime) && (collisionTime <= tickTimeRemaining) && (collisionTime < earliestCollision.mTime))
        {
            earliestCollision = FutureCollision(collisionTime, CollisionType::BallToWallY, mIndex, -1);
        }
    }
    else if (newPositionY + mRadius > MAX_Y)
    {
        const double collisionTime = std::max(0.0, (MAX_Y - mPositionY - mRadius) / mVelocityY);
        if ((0 <= collisionTime) && (collisionTime <= tickTimeRemaining) && (collisionTime < earliestCollision.mTime))
        {
            earliestCollision = FutureCollision(collisionTime, CollisionType::BallToWallY, mIndex, -1);
        }
    }
    return earliestCollision;
}

int Ball::index() const
{
    return mIndex;
}

double Ball::positionX() const
{
    return mPositionX;
}

double Ball::positionY() const
{
    return mPositionY;
}

double Ball::velocityX() const
{
    return mVelocityX;
}

double Ball::velocityY() const
{
    return mVelocityY;
}

double Ball::angularVelocity() const
{
    return mAngularVelocity;
}

double Ball::angle() const
{
    return mAngle;
}

double Ball::radius() const
{
    return mRadius;
}

double Ball::mass() const
{
    return mMass;
}

double Ball::inertia() const
{
    return mInertia;
}

Color Ball::color() const
{
    return mColor;
}