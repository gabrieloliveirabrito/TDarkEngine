#include <Primitives/Geometry.h>
#include <Primitives/PrimitiveBuilders.h>
#include <algorithm>

namespace TDarkEngine::Primitives {
    std::vector<Vertex3D> BuildRectangleVertices(const PrimitiveParams& params) {
        const float halfWidth = params.width * 0.5f;
        const float halfHeight = params.height * 0.5f;
        const float extent = std::max(halfWidth, halfHeight);

        const Vertex3D a = Geometry::MakeVertex(-halfWidth, -halfHeight, 0.0f, extent, params);
        const Vertex3D b = Geometry::MakeVertex( halfWidth, -halfHeight, 0.0f, extent, params);
        const Vertex3D c = Geometry::MakeVertex( halfWidth,  halfHeight, 0.0f, extent, params);
        const Vertex3D d = Geometry::MakeVertex(-halfWidth,  halfHeight, 0.0f, extent, params);

        std::vector<Vertex3D> vertices;
        Geometry::AppendQuad(vertices, a, b, c, d);
        return vertices;
    }
}
