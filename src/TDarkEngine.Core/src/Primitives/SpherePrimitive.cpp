#include <Primitives/Geometry.h>
#include <Primitives/PrimitiveBuilders.h>
#include <algorithm>
#include <cmath>

namespace TDarkEngine::Primitives {
    std::vector<Vertex3D> BuildSphereVertices(const PrimitiveParams& params) {
        const float radius = params.radius;
        const int segments = std::max(3, params.segments);
        const int rings = std::max(2, params.rings);
        constexpr float kPi = 3.1415926535f;
        constexpr float kTwoPi = 6.28318530718f;

        auto point = [&](int ring, int segment) {
            const float theta = kPi * static_cast<float>(ring) / static_cast<float>(rings);
            const float phi = kTwoPi * static_cast<float>(segment) / static_cast<float>(segments);
            const float y = std::cos(theta) * radius;
            const float ringRadius = std::sin(theta) * radius;
            const float x = ringRadius * std::cos(phi);
            const float z = ringRadius * std::sin(phi);
            return Geometry::MakeVertex(x, y, z, radius, params);
        };

        std::vector<Vertex3D> vertices;
        vertices.reserve(static_cast<size_t>(segments) * static_cast<size_t>(rings) * 6);

        for (int ring = 0; ring < rings; ++ring) {
            for (int segment = 0; segment < segments; ++segment) {
                const Vertex3D a = point(ring, segment);
                const Vertex3D b = point(ring + 1, segment);
                const Vertex3D c = point(ring + 1, segment + 1);
                const Vertex3D d = point(ring, segment + 1);
                Geometry::AppendQuad(vertices, a, b, c, d);
            }
        }

        return vertices;
    }
}
