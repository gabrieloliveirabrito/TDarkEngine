#include <Primitives/Geometry.h>
#include <Primitives/PrimitiveBuilders.h>
#include <algorithm>
#include <cmath>

namespace TDarkEngine::Primitives {
    std::vector<Vertex3D> BuildCylinderVertices(const PrimitiveParams& params) {
        const float radius = params.radius;
        const float halfHeight = params.height * 0.5f;
        const int segments = std::max(3, params.segments);
        const float extent = std::max(radius, halfHeight);
        constexpr float kTwoPi = 6.28318530718f;

        std::vector<Vertex3D> vertices;
        vertices.reserve(static_cast<size_t>(segments) * 12);

        const Vertex3D topCenter = Geometry::MakeVertex(0.0f, halfHeight, 0.0f, extent, params);
        const Vertex3D bottomCenter = Geometry::MakeVertex(0.0f, -halfHeight, 0.0f, extent, params);

        for (int i = 0; i < segments; ++i) {
            const float a0 = kTwoPi * static_cast<float>(i) / static_cast<float>(segments);
            const float a1 = kTwoPi * static_cast<float>(i + 1) / static_cast<float>(segments);

            const float x0 = std::cos(a0) * radius;
            const float z0 = std::sin(a0) * radius;
            const float x1 = std::cos(a1) * radius;
            const float z1 = std::sin(a1) * radius;

            const Vertex3D top0 = Geometry::MakeVertex(x0, halfHeight, z0, extent, params);
            const Vertex3D top1 = Geometry::MakeVertex(x1, halfHeight, z1, extent, params);
            const Vertex3D bottom0 = Geometry::MakeVertex(x0, -halfHeight, z0, extent, params);
            const Vertex3D bottom1 = Geometry::MakeVertex(x1, -halfHeight, z1, extent, params);

            Geometry::AppendQuad(vertices, bottom0, bottom1, top1, top0);
            Geometry::AppendTriangle(vertices, topCenter, top0, top1);
            Geometry::AppendTriangle(vertices, bottomCenter, bottom1, bottom0);
        }

        return vertices;
    }
}
