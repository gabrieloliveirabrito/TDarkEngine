#include <Primitives/Geometry.h>
#include <Primitives/PrimitiveBuilders.h>
#include <algorithm>
#include <cmath>

namespace TDarkEngine::Primitives {
    std::vector<Vertex3D> BuildConeVertices(const PrimitiveParams& params) {
        const float radius = params.radius;
        const float halfHeight = params.height * 0.5f;
        const int segments = std::max(3, params.segments);
        const float extent = std::max(radius, halfHeight);
        constexpr float kTwoPi = 6.28318530718f;

        std::vector<Vertex3D> vertices;
        vertices.reserve(static_cast<size_t>(segments) * 6);

        const Vertex3D apex = Geometry::MakeVertex(0.0f, halfHeight, 0.0f, extent, params);
        const Vertex3D baseCenter = Geometry::MakeVertex(0.0f, -halfHeight, 0.0f, extent, params);

        for (int i = 0; i < segments; ++i) {
            const float a0 = kTwoPi * static_cast<float>(i) / static_cast<float>(segments);
            const float a1 = kTwoPi * static_cast<float>(i + 1) / static_cast<float>(segments);

            const Vertex3D p0 = Geometry::MakeVertex(
                std::cos(a0) * radius, -halfHeight, std::sin(a0) * radius, extent, params);
            const Vertex3D p1 = Geometry::MakeVertex(
                std::cos(a1) * radius, -halfHeight, std::sin(a1) * radius, extent, params);

            Geometry::AppendTriangle(vertices, apex, p0, p1);
            Geometry::AppendTriangle(vertices, baseCenter, p1, p0);
        }

        return vertices;
    }
}
