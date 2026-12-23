// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.geometry;

import std;

export namespace ps {

inline float rad2deg(float rad) noexcept
{
    return float(rad * 180.0 / std::numbers::pi);
}

inline float deg2rad(float deg) noexcept
{
    return float(deg * std::numbers::pi / 180.0);
}

struct Point
{
    inline Point() noexcept : x(0.0f), y(0.0f) {}
    inline Point(float x_, float y_) noexcept : x(x_), y(y_) {}
    float x;
    float y;
};

inline bool operator==(const Point& left, const Point& right) noexcept
{
    return left.x == right.x && left.y == right.y;
}

inline bool operator!=(const Point& left, const Point& right) noexcept
{
    return !(left == right);
}

float Distance(const Point& start, const Point& end) noexcept;

struct Vector
{
    inline Vector() noexcept : x(0.0f), y(0.0f) {}
    inline Vector(float x_, float y_) noexcept : x(x_), y(y_) {}
    inline Vector(const Point& p, const Point& q) noexcept : x(q.x - p.x), y(q.y - p.y) {}
    float Length() const noexcept;
    inline Point ToPoint() const noexcept { return Point(x, y); }
    float x;
    float y;
};

inline bool operator==(const Vector& v, const Vector& u) noexcept
{
    return v.x == u.x && v.y == u.y;
}

inline bool operator!=(const Vector& v, const Vector& u) noexcept
{
    return !(v == u);
}

inline Vector operator*(const Vector& v, float a) noexcept
{
    return Vector(v.x * a, v.y * a);
}

inline Vector operator+(const Vector& v, const Vector& u) noexcept
{
    return Vector(v.x + u.x, v.y + u.y);
}

inline Vector operator-(const Vector& v, const Vector& u) noexcept
{
    return Vector(v.x - u.x, v.y - u.y);
}

Vector UnitVector(const Vector& v) noexcept;

inline float Dot(const Vector& u, const Vector& v) noexcept
{
    return u.x * v.x + u.y * v.y;
}

inline float ProjectionFactor(const Vector& v, const Vector& u) noexcept
{
    return Dot(v, u * (1 / u.Length()));
}

Vector Projection(const Vector& v, const Vector& u) noexcept;

Vector Rotate(const Vector& v, float angle) noexcept;

inline float Slope(const Vector& v) noexcept
{
    return v.y / v.x;
}

float AngleBetween(const Vector& v, const Vector& u) noexcept;

void ComputeTangentPointsOfCircleAndTwoLines(const Point& p, const Point& q, const Point& r, float radius, 
    Point& t0, Point& t1, Point& o, float& angle1, float& angle2) noexcept;

} // ps
