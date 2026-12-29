#pragma once

#include <cmath>

namespace TDarkEngine::Math {
    struct Vector3 {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;

        constexpr Vector3() = default;
        constexpr Vector3(float value) : x(value), y(value), z(value) {}
        constexpr Vector3(float xValue, float yValue, float zValue)
            : x(xValue), y(yValue), z(zValue) {}

        static constexpr Vector3 Zero() { return {0.0f, 0.0f, 0.0f}; }
        static constexpr Vector3 One() { return {1.0f, 1.0f, 1.0f}; }
        static constexpr Vector3 UnitX() { return {1.0f, 0.0f, 0.0f}; }
        static constexpr Vector3 UnitY() { return {0.0f, 1.0f, 0.0f}; }
        static constexpr Vector3 UnitZ() { return {0.0f, 0.0f, 1.0f}; }

        float LengthSquared() const { return x * x + y * y + z * z; }
        float Length() const { return std::sqrt(LengthSquared()); }

        Vector3 Normalized() const {
            const float length = Length();
            if (length <= 1e-6f) return Zero();
            return *this / length;
        }

        static Vector3 Normalize(const Vector3& value) { return value.Normalized(); }
        static Vector3 Direction(const Vector3& from, const Vector3& to) {
            return (to - from).Normalized();
        }
        static float Dot(const Vector3& left, const Vector3& right) {
            return left.x * right.x + left.y * right.y + left.z * right.z;
        }
        static Vector3 Cross(const Vector3& left, const Vector3& right) {
            return {
                left.y * right.z - left.z * right.y,
                left.z * right.x - left.x * right.z,
                left.x * right.y - left.y * right.x
            };
        }
        static float Distance(const Vector3& left, const Vector3& right) {
            return (left - right).Length();
        }
        static float DistanceSquared(const Vector3& left, const Vector3& right) {
            return (left - right).LengthSquared();
        }

        Vector3 operator+(const Vector3& other) const {
            return {x + other.x, y + other.y, z + other.z};
        }
        Vector3 operator-(const Vector3& other) const {
            return {x - other.x, y - other.y, z - other.z};
        }
        Vector3 operator-() const { return {-x, -y, -z}; }
        Vector3 operator*(const Vector3& other) const {
            return {x * other.x, y * other.y, z * other.z};
        }
        Vector3 operator/(const Vector3& other) const {
            return {x / other.x, y / other.y, z / other.z};
        }
        Vector3 operator*(float scalar) const { return {x * scalar, y * scalar, z * scalar}; }
        Vector3 operator/(float scalar) const { return {x / scalar, y / scalar, z / scalar}; }

        Vector3& operator+=(const Vector3& other) {
            x += other.x; y += other.y; z += other.z; return *this;
        }
        Vector3& operator-=(const Vector3& other) {
            x -= other.x; y -= other.y; z -= other.z; return *this;
        }
        Vector3& operator*=(float scalar) {
            x *= scalar; y *= scalar; z *= scalar; return *this;
        }
        Vector3& operator/=(float scalar) {
            x /= scalar; y /= scalar; z /= scalar; return *this;
        }

        bool ApproximatelyEquals(const Vector3& other, float epsilon = 1e-5f) const {
            return std::fabs(x - other.x) <= epsilon &&
                   std::fabs(y - other.y) <= epsilon &&
                   std::fabs(z - other.z) <= epsilon;
        }

        bool operator==(const Vector3& other) const {
            return x == other.x && y == other.y && z == other.z;
        }
        bool operator!=(const Vector3& other) const { return !(*this == other); }
    };

    inline Vector3 operator*(float scalar, const Vector3& value) {
        return value * scalar;
    }
}
