#pragma once

#include <Math/Vector3.h>
#include <algorithm>
#include <cmath>

namespace TDarkEngine::Math {
    struct Quaternion {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        float w = 1.0f;

        constexpr Quaternion() = default;
        constexpr Quaternion(float xValue, float yValue, float zValue, float wValue)
            : x(xValue), y(yValue), z(zValue), w(wValue) {}

        static constexpr Quaternion Identity() { return {0.0f, 0.0f, 0.0f, 1.0f}; }

        float LengthSquared() const { return x * x + y * y + z * z + w * w; }
        float Length() const { return std::sqrt(LengthSquared()); }

        Quaternion Normalized() const {
            const float length = Length();
            if (length <= 1e-6f) return Identity();
            return {x / length, y / length, z / length, w / length};
        }

        static Quaternion Normalize(const Quaternion& value) { return value.Normalized(); }

        Quaternion Conjugate() const { return {-x, -y, -z, w}; }

        Quaternion Inverse() const {
            const float lengthSquared = LengthSquared();
            if (lengthSquared <= 1e-12f) return Identity();
            const Quaternion conjugate = Conjugate();
            const float inverseLengthSquared = 1.0f / lengthSquared;
            return {
                conjugate.x * inverseLengthSquared,
                conjugate.y * inverseLengthSquared,
                conjugate.z * inverseLengthSquared,
                conjugate.w * inverseLengthSquared
            };
        }

        static float Dot(const Quaternion& left, const Quaternion& right) {
            return left.x * right.x + left.y * right.y + left.z * right.z + left.w * right.w;
        }

        static Quaternion FromAxisAngle(const Vector3& axis, float angleRadians) {
            const Vector3 normalizedAxis = axis.Normalized();
            if (normalizedAxis.LengthSquared() <= 1e-12f) return Identity();
            const float halfAngle = angleRadians * 0.5f;
            const float sine = std::sin(halfAngle);
            return {
                normalizedAxis.x * sine,
                normalizedAxis.y * sine,
                normalizedAxis.z * sine,
                std::cos(halfAngle)
            };
        }

        // Rotation order: Y (yaw), then X (pitch), then Z (roll) => Z * X * Y.
        static Quaternion FromEulerAngles(float xRadians, float yRadians, float zRadians) {
            const Quaternion rotationX = FromAxisAngle(Vector3::UnitX(), xRadians);
            const Quaternion rotationY = FromAxisAngle(Vector3::UnitY(), yRadians);
            const Quaternion rotationZ = FromAxisAngle(Vector3::UnitZ(), zRadians);
            return rotationZ * rotationX * rotationY;
        }

        static Quaternion FromEulerAngles(const Vector3& eulerRadians) {
            return FromEulerAngles(eulerRadians.x, eulerRadians.y, eulerRadians.z);
        }

        static Quaternion FromEulerAnglesDegrees(float xDegrees, float yDegrees, float zDegrees) {
            constexpr float degreesToRadians = 3.14159265358979323846f / 180.0f;
            return FromEulerAngles(
                xDegrees * degreesToRadians,
                yDegrees * degreesToRadians,
                zDegrees * degreesToRadians);
        }

        // Converts to Euler degrees using the same Z * X * Y order as FromEulerAnglesDegrees.
        Vector3 ToEulerAnglesDegrees() const {
            constexpr float radiansToDegrees = 180.0f / 3.14159265358979323846f;
            const Quaternion q = Normalized();

            const float sinPitch = std::clamp(2.0f * (q.y * q.z + q.w * q.x), -1.0f, 1.0f);
            const float pitch = std::asin(sinPitch);
            float yaw = 0.0f;
            float roll = 0.0f;

            if (std::fabs(sinPitch) < 0.9999f) {
                yaw = std::atan2(2.0f * (q.w * q.y - q.x * q.z),
                    1.0f - 2.0f * (q.x * q.x + q.y * q.y));
                roll = std::atan2(2.0f * (q.w * q.z - q.x * q.y),
                    1.0f - 2.0f * (q.x * q.x + q.z * q.z));
            } else {
                // Gimbal lock: choose roll = 0 and put the remaining rotation in yaw.
                yaw = std::atan2(-2.0f * (q.x * q.z - q.w * q.y),
                    1.0f - 2.0f * (q.y * q.y + q.z * q.z));
            }

            return {
                pitch * radiansToDegrees,
                yaw * radiansToDegrees,
                roll * radiansToDegrees
            };
        }

        static Quaternion Slerp(const Quaternion& from, const Quaternion& to, float t) {
            Quaternion start = from.Normalized();
            Quaternion end = to.Normalized();
            float cosine = Dot(start, end);
            if (cosine < 0.0f) {
                cosine = -cosine;
                end = {-end.x, -end.y, -end.z, -end.w};
            }

            if (cosine > 0.9995f) {
                return Quaternion(
                    start.x + (end.x - start.x) * t,
                    start.y + (end.y - start.y) * t,
                    start.z + (end.z - start.z) * t,
                    start.w + (end.w - start.w) * t).Normalized();
            }

            const float angle = std::acos(std::clamp(cosine, -1.0f, 1.0f));
            const float sine = std::sin(angle);
            const float startWeight = std::sin((1.0f - t) * angle) / sine;
            const float endWeight = std::sin(t * angle) / sine;
            return {
                start.x * startWeight + end.x * endWeight,
                start.y * startWeight + end.y * endWeight,
                start.z * startWeight + end.z * endWeight,
                start.w * startWeight + end.w * endWeight
            };
        }

        // Compose rotations: applies right first, then left.
        Quaternion operator*(const Quaternion& right) const {
            return {
                w * right.x + x * right.w + y * right.z - z * right.y,
                w * right.y - x * right.z + y * right.w + z * right.x,
                w * right.z + x * right.y - y * right.x + z * right.w,
                w * right.w - x * right.x - y * right.y - z * right.z
            };
        }

        Vector3 operator*(const Vector3& vector) const {
            const Vector3 axis{x, y, z};
            const Vector3 twiceCross = 2.0f * Vector3::Cross(axis, vector);
            return vector + w * twiceCross + Vector3::Cross(axis, twiceCross);
        }

        Quaternion operator+(const Quaternion& other) const {
            return {x + other.x, y + other.y, z + other.z, w + other.w};
        }
        Quaternion operator-(const Quaternion& other) const {
            return {x - other.x, y - other.y, z - other.z, w - other.w};
        }
        Quaternion operator*(float scalar) const {
            return {x * scalar, y * scalar, z * scalar, w * scalar};
        }

        Vector3 Rotate(const Vector3& vector) const { return *this * vector; }

        bool ApproximatelyEquals(const Quaternion& other, float epsilon = 1e-5f) const {
            return std::fabs(x - other.x) <= epsilon &&
                   std::fabs(y - other.y) <= epsilon &&
                   std::fabs(z - other.z) <= epsilon &&
                   std::fabs(w - other.w) <= epsilon;
        }

        bool operator==(const Quaternion& other) const {
            return x == other.x && y == other.y && z == other.z && w == other.w;
        }
        bool operator!=(const Quaternion& other) const { return !(*this == other); }
    };

    inline Quaternion operator*(float scalar, const Quaternion& value) {
        return value * scalar;
    }
}
