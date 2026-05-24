#ifndef GeometryH
#define GeometryH

struct Vec2
{
    double x;
    double y;
};

Vec2 operator+(const Vec2& a, const Vec2& b);
Vec2 operator-(const Vec2& a, const Vec2& b);
Vec2 operator*(const Vec2& v, double s);

double Dot(const Vec2& a, const Vec2& b);
double Length(const Vec2& v);
double Distance(const Vec2& a, const Vec2& b);

Vec2 Normalize(const Vec2& v);
Vec2 PerpendicularLeft(const Vec2& v);
Vec2 PerpendicularRight(const Vec2& v);

struct LineSegment
{
    Vec2 p0;
    Vec2 p1;
};

struct ArcSegment
{
    Vec2 p0;
    Vec2 p1;

    Vec2 center;
    double radius;
    double startAngle;
    double endAngle;
    bool clockwise;
};

bool BuildTangentArc(
    const Vec2& p0,
    const Vec2& p1,
    const Vec2& tangentStart,
    ArcSegment& outArc
);

#endif