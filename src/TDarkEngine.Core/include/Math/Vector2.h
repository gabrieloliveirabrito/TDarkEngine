#pragma once

#include <cmath>

namespace TDarkEngine::Math {
    struct Vector2 {
        float x = 0.0f;
        float y = 0.0f;

        constexpr Vector2() = default;
        constexpr Vector2(float value) : x(value), y(value) {}
        constexpr Vector2(float xValue, float yValue) : x(xValue), y(yValue) {}

        static constexpr Vector2 Zero() { return {0.0f, 0.0f}; }
        static constexpr Vector2 One() { return {1.0f, 1.0f}; }
        static constexpr Vector2 UnitX() { return {1.0f, 0.0f}; }
        static constexpr Vector2 UnitY() { return {0.0f, 1.0f}; }

        float LengthSquared() const { return x * x + y * y; }
        float Length() const { return std::sqrt(LengthSquared()); }

        Vector2 Normalized() const {
            const float length = Length();
            if (length <= 1e-6f) return Zero();
            return *this / length;
        }

        static Vector2 Normalize(const Vector2& value) { return value.Normalized(); }
        static float Dot(const Vector2& left, const Vector2& right) {
            return left.x * right.x + left.y * right.y;
        }
        static float Distance(const Vector2& left, const Vector2& right) {
            return (left - right).Length();
        }
        static float DistanceSquared(const Vector2& left, const Vector2& right) {
            return (left - right).LengthSquared();
        }

        Vector2 operator+(const Vector2& other) const { return {x + other.x, y + other.y}; }
        Vector2 operator-(const Vector2& other) const { return {x - other.x, y - other.y}; }
        Vector2 operator-() const { return {-x, -y}; }
        Vector2 operator*(const Vector2& other) const { return {x * other.x, y * other.y}; }
        Vector2 operator/(const Vector2& other) const { return {x / other.x, y / other.y}; }
        Vector2 operator*(float scalar) const { return {x * scalar, y * scalar}; }
        Vector2 operator/(float scalar) const { return {x / scalar, y / scalar}; }

        Vector2& operator+=(const Vector2& other) { x += other.x; y += other.y; return *this; }
        Vector2& operator-=(const Vector2& other) { x -= other.x; y -= other.y; return *this; }
        Vector2& operator*=(float scalar) { x *= scalar; y *= scalar; return *this; }
        Vector2& operator/=(float scalar) { x /= scalar; y /= scalar; return *this; }

        bool ApproximatelyEquals(const Vector2& other, float epsilon = 1e-5f) const {
            return std::fabs(x - other.x) <= epsilon && std::fabs(y - other.y) <= epsilon;
        }

        bool operator==(const Vector2& other) const {
            return x == other.x && y == other.y;
        }
        bool operator!=(const Vector2& other) const { return !(*this == other); }
    };

    inline Vector2 operator*(float scalar, const Vector2& value) {
        return value * scalar;
    }
}
