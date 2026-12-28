#pragma once

#include <cmath>

namespace TDarkEngine::Math {
    struct Vertex3D {
        float x, y, z;
        float r, g, b;
    };

    struct Vertex2D {
        float x, y, z;
        float r, g, b;
    };

    inline Vertex3D RotateVertex(const Vertex3D& v, float angle) {
        const float halfAngle = angle * 0.5f;
        const float cx = std::cos(halfAngle);
        const float sx = std::sin(halfAngle);
        const float y1 = v.y * cx - v.z * sx;
        const float z1 = v.y * sx + v.z * cx;

        const float cy = std::cos(angle);
        const float sy = std::sin(angle);
        const float x2 = v.x * cy + z1 * sy;
        const float z2 = -v.x * sy + z1 * cy;

        return {x2, y1, z2, v.r, v.g, v.b};
    }

    inline Vertex2D ProjectVertex(const Vertex3D& v, float aspect) {
        const float distance = 3.5f;
        const float z = v.z - distance;
        constexpr float fovRadians = 45.0f * 3.1415926535f / 180.0f;
        const float f = 1.0f / std::tan(fovRadians * 0.5f);

        const float x = (v.x * f / aspect) / (-z);
        const float y = (v.y * f) / (-z);

        return {x, y, -z, v.r, v.g, v.b};
    }
}
