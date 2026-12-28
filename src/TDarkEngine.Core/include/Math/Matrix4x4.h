#pragma once

#include <Math/Quaternion.h>
#include <Math/Vector3.h>
#include <cmath>
#include <cstring>

namespace TDarkEngine::Math {
    // Column-vector convention, column-major storage: m[column * 4 + row].
    // Translation lives at m[12], m[13], m[14].
    struct Matrix4x4 {
        float m[16];

        Matrix4x4() {
            SetIdentity();
        }

        static Matrix4x4 Identity() {
            return Matrix4x4();
        }

        static Matrix4x4 FromArray(const float values[16]) {
            Matrix4x4 result;
            std::memcpy(result.m, values, sizeof(result.m));
            return result;
        }

        static Matrix4x4 Translation(const Vector3& position) {
            Matrix4x4 result;
            result.m[12] = position.x;
            result.m[13] = position.y;
            result.m[14] = position.z;
            return result;
        }

        static Matrix4x4 Scale(const Vector3& scale) {
            Matrix4x4 result;
            result.m[0] = scale.x;
            result.m[5] = scale.y;
            result.m[10] = scale.z;
            return result;
        }

        static Matrix4x4 Rotation(const Quaternion& rotation) {
            const Quaternion q = rotation.Normalized();
            const float xx = q.x * q.x;
            const float yy = q.y * q.y;
            const float zz = q.z * q.z;
            const float xy = q.x * q.y;
            const float xz = q.x * q.z;
            const float yz = q.y * q.z;
            const float wx = q.w * q.x;
            const float wy = q.w * q.y;
            const float wz = q.w * q.z;

            Matrix4x4 result;
            result.m[0] = 1.0f - 2.0f * (yy + zz);
            result.m[1] = 2.0f * (xy + wz);
            result.m[2] = 2.0f * (xz - wy);
            result.m[3] = 0.0f;

            result.m[4] = 2.0f * (xy - wz);
            result.m[5] = 1.0f - 2.0f * (xx + zz);
            result.m[6] = 2.0f * (yz + wx);
            result.m[7] = 0.0f;

            result.m[8] = 2.0f * (xz + wy);
            result.m[9] = 2.0f * (yz - wx);
            result.m[10] = 1.0f - 2.0f * (xx + yy);
            result.m[11] = 0.0f;
            return result;
        }

        static Matrix4x4 TRS(
            const Vector3& position,
            const Quaternion& rotation,
            const Vector3& scale) {
            return Translation(position) * Rotation(rotation) * Scale(scale);
        }

        Matrix4x4 operator*(const Matrix4x4& right) const {
            Matrix4x4 result;
            for (int column = 0; column < 4; ++column) {
                for (int row = 0; row < 4; ++row) {
                    float value = 0.0f;
                    for (int k = 0; k < 4; ++k) {
                        value += m[k * 4 + row] * right.m[column * 4 + k];
                    }
                    result.m[column * 4 + row] = value;
                }
            }
            return result;
        }

        Vector3 TransformPoint(const Vector3& point) const {
            return {
                m[0] * point.x + m[4] * point.y + m[8] * point.z + m[12],
                m[1] * point.x + m[5] * point.y + m[9] * point.z + m[13],
                m[2] * point.x + m[6] * point.y + m[10] * point.z + m[14]
            };
        }

        Vector3 TransformVector(const Vector3& vector) const {
            return {
                m[0] * vector.x + m[4] * vector.y + m[8] * vector.z,
                m[1] * vector.x + m[5] * vector.y + m[9] * vector.z,
                m[2] * vector.x + m[6] * vector.y + m[10] * vector.z
            };
        }

        bool ApproximatelyEquals(const Matrix4x4& other, float epsilon = 1e-5f) const {
            for (int i = 0; i < 16; ++i) {
                if (std::fabs(m[i] - other.m[i]) > epsilon) return false;
            }
            return true;
        }

        void SetIdentity() {
            std::memset(m, 0, sizeof(m));
            m[0] = 1.0f;
            m[5] = 1.0f;
            m[10] = 1.0f;
            m[15] = 1.0f;
        }

        bool IsIdentity() const {
            static const Matrix4x4 identity;
            return ApproximatelyEquals(identity);
        }
    };
}
