// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.geometry;

namespace ps {

float Distance(const Point& start, const Point& end) noexcept
{
    float dx = std::fabs(start.x - end.x);
    float dy = std::fabs(start.y - end.y);
    float distance = std::sqrt(dx * dx + dy * dy);
    return distance;
}

Vector::Vector(const Point& p, const Point& q) noexcept : x(q.x - p.x), y(q.y - p.y)
{
}

float Vector::Length() const noexcept
{
    return std::sqrt(x * x + y * y);
}

Vector UnitVector(const Vector& v) noexcept
{
    float length = v.Length();
    return v * (1 / length);
}

Vector Projection(const Vector& v, const Vector& u) noexcept
{
    return UnitVector(u) * ProjectionFactor(v, u);
}

Vector Rotate(const Vector& v, float angle) noexcept
{
    float cosTheta = std::cos(deg2rad(angle));
    float sinTheta = std::sin(deg2rad(angle));
    Vector r(v.x * cosTheta + v.y * -sinTheta, v.x * sinTheta + v.y * cosTheta);
    return r;
}

float AngleBetween(const Vector& v, const Vector& u) noexcept
{
    float angle = rad2deg(std::acos(Dot(v, u) / (v.Length() * u.Length())));
    return angle;
}

void ComputeTangentPointsOfCircleAndTwoLines(const Point& p, const Point& q, const Point& r, float radius, 
    Point& t0, Point& t1, Point& o, float& angle1, float& angle2) noexcept
{
    Vector v(q, p);
    Vector u(q, r);
    Vector w = UnitVector(u - Projection(u, v)) * radius;
    float theta = AngleBetween(v, u);
    float thetaPer2 = theta / 2;
    float a = std::fabs(radius * std::cos(deg2rad(thetaPer2)) / std::sin(deg2rad(thetaPer2)));
    Vector tv0 = UnitVector(v) * a;
    Vector tv1 = UnitVector(u) * a;
    t0 = Point(q.x + tv0.x, q.y + tv0.y);
    t1 = Point(q.x + tv1.x, q.y + tv1.y);
    o = Point(q.x + tv0.x + w.x, q.y + tv0.y + w.y);
    Vector unitx(1, 0);
    Vector ot0(o, t0);
    angle1 = AngleBetween(unitx, ot0);
    Vector ot1(o, t1);
    angle2 = AngleBetween(unitx, ot1);
}

} // ps
