#include <Primitives/Geometry.h>
#include <Primitives/PrimitiveBuilders.h>
#include <cmath>

namespace TDarkEngine::Primitives {
    std::vector<Vertex3D> BuildTriangleVertices(const PrimitiveParams& params) {
        const float radius = params.radius;
        constexpr float kPi = 3.1415926535f;
        constexpr float kHalfPi = kPi * 0.5f;
        constexpr float kStep = (2.0f * kPi) / 3.0f;

        auto point = [&](float angle) {
            return Geometry::MakeVertex(
                std::cos(angle) * radius,
                std::sin(angle) * radius,
                0.0f,
                radius,
                params);
        };

        const Vertex3D a = point(kHalfPi);
        const Vertex3D b = point(kHalfPi + kStep);
        const Vertex3D c = point(kHalfPi + 2.0f * kStep);

        std::vector<Vertex3D> vertices;
        Geometry::AppendTriangle(vertices, a, b, c);
        return vertices;
    }
}
