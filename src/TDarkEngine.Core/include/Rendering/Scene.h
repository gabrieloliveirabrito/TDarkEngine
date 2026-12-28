#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

namespace TDarkEngine::Rendering {
    struct Vertex3D {
        float x, y, z;
        float r, g, b;
    };

    struct Vertex2D {
        float x, y, z;
        float r, g, b;
    };

    inline std::array<Vertex3D, 36> CreateCubeVertices() {
        constexpr float h = 0.5f;
        struct P { float x, y, z; };

        static constexpr P faces[6][4] = {
            // +Z
            {{-h, -h,  h}, { h, -h,  h}, { h,  h,  h}, {-h,  h,  h}},
            // -Z
            {{ h, -h, -h}, {-h, -h, -h}, {-h,  h, -h}, { h,  h, -h}},
            // +X
            {{ h, -h,  h}, { h, -h, -h}, { h,  h, -h}, { h,  h,  h}},
            // -X
            {{-h, -h, -h}, {-h, -h,  h}, {-h,  h,  h}, {-h,  h, -h}},
            // +Y
            {{-h,  h,  h}, { h,  h,  h}, { h,  h, -h}, {-h,  h, -h}},
            // -Y
            {{-h, -h, -h}, { h, -h, -h}, { h, -h,  h}, {-h, -h,  h}}
        };

        static constexpr int order[6] = {0, 1, 2, 0, 2, 3};

        std::array<Vertex3D, 36> vertices{};
        size_t index = 0;
        for (int face = 0; face < 6; ++face) {
            for (int k = 0; k < 6; ++k) {
                const P& p = faces[face][order[k]];
                vertices[index++] = {p.x, p.y, p.z, p.x + h, p.y + h, p.z + h};
            }
        }
        return vertices;
    }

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

    inline std::vector<Vertex2D> BuildCube2D(float angle, float aspect) {
        const std::array<Vertex3D, 36> base = CreateCubeVertices();
        std::array<Vertex3D, 36> rotated{};
        for (size_t i = 0; i < base.size(); ++i) {
            rotated[i] = RotateVertex(base[i], angle);
        }

        struct FaceInfo {
            int index;
            float depth;
        };
        std::array<FaceInfo, 6> faces{};
        for (int face = 0; face < 6; ++face) {
            float sum = 0.0f;
            for (int k = 0; k < 6; ++k) {
                sum += rotated[face * 6 + k].z;
            }
            faces[face] = {face, sum / 6.0f};
        }

        // Mais distante primeiro (z mais negativo -> menor valor)
        std::sort(faces.begin(), faces.end(), [](const FaceInfo& a, const FaceInfo& b) {
            return a.depth < b.depth;
        });

        std::vector<Vertex2D> result;
        result.reserve(36);
        for (const FaceInfo& face : faces) {
            for (int k = 0; k < 6; ++k) {
                result.push_back(ProjectVertex(rotated[face.index * 6 + k], aspect));
            }
        }
        return result;
    }
}
