/**
 * \file
 * \author Jonathan Holmes
 * \author Ginam park
 * \date 2025 Fall
 * \par CS200 Computer Graphics I
 * \copyright DigiPen Institute of Technology
 */

#include "Vec2.hpp"

namespace Math
{
    ivec2::ivec2(const vec2& v) noexcept : x(static_cast<int>(v.x)), y(static_cast<int>(v.y)) {}

    std::ostream& operator<<(std::ostream& os, const ivec2& v) { os << "{" << v.x << ", " << v.y << "}"; return os; }
    std::istream& operator>>(std::istream& is, ivec2& v) { is >> v.x >> v.y; return is; }

    std::ostream& operator<<(std::ostream& os, const vec2& v) { os << "{" << v.x << ", " << v.y << "}"; return os; }
    std::istream& operator>>(std::istream& is, vec2& v) { is >> v.x >> v.y; return is; }

    double vec2::Length() const noexcept
    {
        return std::sqrt(SquaredLength());
    }

    double vec2::SquaredLength() const noexcept
    {
        return x * x + y * y;
    }

    vec2& vec2::Normalize() noexcept
    {
        const double len = Length();
        if (len > 0.0)
        {
            x /= len;
            y /= len;
        }
        return *this;
    }
    
    double Dot(const vec2& v1, const vec2& v2) noexcept
    {
        return v1.x * v2.x + v1.y * v2.y;
    }
    
    vec2 Normalized(const vec2& v) noexcept
    {
        return vec2(v).Normalize();
    }
    
    double DistanceBetween(const vec2& p1, const vec2& p2) noexcept
    {
        return (p2 - p1).Length();
    }
    
    double SquaredDistanceBetween(const vec2& p1, const vec2& p2) noexcept
    {
        return (p2 - p1).SquaredLength();
    }
}