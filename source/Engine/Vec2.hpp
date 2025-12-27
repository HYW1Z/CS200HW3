/**
 * \file
 * \author Jonathan Holmes
 * \author Ginam park
 * \date 2025 Fall
 * \par CS200 Computer Graphics I
 * \copyright DigiPen Institute of Technology
 */

#pragma once
#include <iostream>
#include <cmath> // Required for std::sqrt

namespace Math
{
    struct [[nodiscard]] vec2;

    // (ivec2 struct and its operators remain the same)
    struct [[nodiscard]] ivec2
    {
        int x{0};
        int y{0};

        constexpr ivec2() noexcept = default;
        constexpr ivec2(int x_val, int y_val) noexcept : x(x_val), y(y_val) {}
        explicit constexpr ivec2(int xy) noexcept : x(xy), y(xy) {}
        explicit ivec2(const vec2& v) noexcept;

        constexpr ivec2& operator+=(const ivec2& rhs) noexcept { x += rhs.x; y += rhs.y; return *this; }
        constexpr ivec2& operator-=(const ivec2& rhs) noexcept { x -= rhs.x; y -= rhs.y; return *this; }
        constexpr ivec2& operator*=(int scalar) noexcept { x *= scalar; y *= scalar; return *this; }
        constexpr ivec2& operator/=(int scalar) noexcept { x /= scalar; y /= scalar; return *this; }
        constexpr ivec2 operator+() const noexcept { return *this; }
        constexpr ivec2 operator-() const noexcept { return {-x, -y}; }
    };

    constexpr ivec2 operator+(const ivec2& lhs, const ivec2& rhs) noexcept { return ivec2(lhs) += rhs; }
    constexpr ivec2 operator-(const ivec2& lhs, const ivec2& rhs) noexcept { return ivec2(lhs) -= rhs; }
    constexpr ivec2 operator*(const ivec2& v, int scalar) noexcept { return ivec2(v) *= scalar; }
    constexpr ivec2 operator*(int scalar, const ivec2& v) noexcept { return ivec2(v) *= scalar; }
    constexpr ivec2 operator/(const ivec2& v, int scalar) noexcept { return ivec2(v) /= scalar; }
    constexpr bool operator==(const ivec2& lhs, const ivec2& rhs) noexcept { return lhs.x == rhs.x && lhs.y == rhs.y; }
    constexpr bool operator!=(const ivec2& lhs, const ivec2& rhs) noexcept { return !(lhs == rhs); }

    std::ostream& operator<<(std::ostream& os, const ivec2& v);
    std::istream& operator>>(std::istream& is, ivec2& v);
    
    struct [[nodiscard]] vec2
    {
        double x{0.0};
        double y{0.0};

        constexpr vec2() noexcept = default;
        constexpr vec2(double x_val, double y_val) noexcept : x(x_val), y(y_val) {}
        explicit constexpr vec2(double xy) noexcept : x(xy), y(xy) {}
        explicit constexpr vec2(const ivec2& v) noexcept : x(static_cast<double>(v.x)), y(static_cast<double>(v.y)) {}

        constexpr vec2& operator+=(const vec2& rhs) noexcept { x += rhs.x; y += rhs.y; return *this; }
        constexpr vec2& operator-=(const vec2& rhs) noexcept { x -= rhs.x; y -= rhs.y; return *this; }
        constexpr vec2& operator*=(double scalar) noexcept { x *= scalar; y *= scalar; return *this; }
        constexpr vec2& operator/=(double scalar) noexcept { x /= scalar; y /= scalar; return *this; }
        constexpr vec2 operator+() const noexcept { return *this; }
        constexpr vec2 operator-() const noexcept { return {-x, -y}; }

        double Length() const noexcept;
        double SquaredLength() const noexcept;
        vec2& Normalize() noexcept;
    };

    constexpr vec2 operator+(const vec2& lhs, const vec2& rhs) noexcept { return vec2(lhs) += rhs; }
    constexpr vec2 operator-(const vec2& lhs, const vec2& rhs) noexcept { return vec2(lhs) -= rhs; }
    constexpr vec2 operator*(const vec2& v, double scalar) noexcept { return vec2(v) *= scalar; }
    constexpr vec2 operator*(double scalar, const vec2& v) noexcept { return vec2(v) *= scalar; }
    constexpr vec2 operator/(const vec2& v, double scalar) noexcept { return vec2(v) /= scalar; }
    constexpr bool operator==(const vec2& lhs, const vec2& rhs) noexcept { return lhs.x == rhs.x && lhs.y == rhs.y; }
    constexpr bool operator!=(const vec2& lhs, const vec2& rhs) noexcept { return !(lhs == rhs); }

    std::ostream& operator<<(std::ostream& os, const vec2& v);
    std::istream& operator>>(std::istream& is, vec2& v);

    double Dot(const vec2& v1, const vec2& v2) noexcept;
    vec2 Normalized(const vec2& v) noexcept;
    double DistanceBetween(const vec2& p1, const vec2& p2) noexcept;
    double SquaredDistanceBetween(const vec2& p1, const vec2& p2) noexcept;
}