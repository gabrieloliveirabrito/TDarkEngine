#include <Primitives/Geometry.h>
#include <Primitives/PrimitiveBuilders.h>
#include <algorithm>
#include <cmath>

namespace TDarkEngine::Primitives {
    std::vector<Vertex3D> BuildCircleVertices(const PrimitiveParams& params) {
        const float radius = params.radius;
        const int segments = std::max(3, params.segments);
        constexpr float kTwoPi = 6.28318530718f;

        std::vector<Vertex3D> vertices;
        vertices.reserve(static_cast<size_t>(segments) * 3);

        const Vertex3D center = Geometry::MakeVertex(0.0f, 0.0f, 0.0f, radius, params);
        for (int i = 0; i < segments; ++i) {
            const float a0 = kTwoPi * static_cast<float>(i) / static_cast<float>(segments);
            const float a1 = kTwoPi * static_cast<float>(i + 1) / static_cast<float>(segments);

            const Vertex3D p0 = Geometry::MakeVertex(
                std::cos(a0) * radius, std::sin(a0) * radius, 0.0f, radius, params);
            const Vertex3D p1 = Geometry::MakeVertex(
                std::cos(a1) * radius, std::sin(a1) * radius, 0.0f, radius, params);

            Geometry::AppendTriangle(vertices, center, p0, p1);
        }

        return vertices;
    }
}
