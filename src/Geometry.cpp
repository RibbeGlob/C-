#include "Geometry.h"

#include <cmath>

Vec2 operator+(const Vec2& a, const Vec2& b)
{
    Vec2 result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    return result;
}

Vec2 operator-(const Vec2& a, const Vec2& b)
{
    Vec2 result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    return result;
}

Vec2 operator*(const Vec2& v, double s)
{
    Vec2 result;
    result.x = v.x * s;
    result.y = v.y * s;
    return result;
}

double Dot(const Vec2& a, const Vec2& b)
{
    return a.x * b.x + a.y * b.y;
}

double Length(const Vec2& v)
{
    return std::sqrt(Dot(v, v));
}

double Distance(const Vec2& a, const Vec2& b)
{
    return Length(a - b);
}

Vec2 Normalize(const Vec2& v)
{
    double len = Length(v);

    if (len < 0.000001)
    {
        Vec2 zero;
        zero.x = 0.0;
        zero.y = 0.0;
        return zero;
    }

    Vec2 result;
    result.x = v.x / len;
    result.y = v.y / len;
    return result;
}

Vec2 PerpendicularLeft(const Vec2& v)
{
    Vec2 result;
    result.x = -v.y;
    result.y = v.x;
    return result;
}

Vec2 PerpendicularRight(const Vec2& v)
{
    Vec2 result;
    result.x = v.y;
    result.y = -v.x;
    return result;
}

bool BuildTangentArc(
    const Vec2& p0,
    const Vec2& p1,
    const Vec2& tangentStart,
    ArcSegment& outArc
)
{
    Vec2 tangent = Normalize(tangentStart);

    if (Length(tangent) < 0.000001)
        return false;

    Vec2 normal = PerpendicularLeft(tangent);
    Vec2 d = p1 - p0;

    if (Length(d) < 1.0)
        return false;

    double denominator = 2.0 * Dot(d, normal);

    if (std::abs(denominator) < 0.000001)
        return false;

    double signedRadius = Dot(d, d) / denominator;

    if (std::abs(signedRadius) < 10.0)
        return false;

    if (std::abs(signedRadius) > 3000.0)
        return false;

    Vec2 center = p0 + normal * signedRadius;

    Vec2 radiusStart = p0 - center;
    Vec2 radiusEnd = p1 - center;

    outArc.p0 = p0;
    outArc.p1 = p1;
    outArc.center = center;
    outArc.radius = std::abs(signedRadius);
    outArc.startAngle = std::atan2(radiusStart.y, radiusStart.x);
    outArc.endAngle = std::atan2(radiusEnd.y, radiusEnd.x);
    outArc.clockwise = signedRadius < 0.0;

    return true;
}