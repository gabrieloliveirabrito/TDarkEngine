#include <Primitives/Geometry.h>
#include <Primitives/PrimitiveBuilders.h>
#include <algorithm>

namespace TDarkEngine::Primitives {
    std::vector<Vertex3D> BuildPlaneVertices(const PrimitiveParams& params) {
        const float halfWidth = params.width * 0.5f;
        const float halfDepth = params.depth * 0.5f;
        const float extent = std::max(halfWidth, halfDepth);

        const Vertex3D a = Geometry::MakeVertex(-halfWidth, 0.0f, -halfDepth, extent, params);
        const Vertex3D b = Geometry::MakeVertex( halfWidth, 0.0f, -halfDepth, extent, params);
        const Vertex3D c = Geometry::MakeVertex( halfWidth, 0.0f,  halfDepth, extent, params);
        const Vertex3D d = Geometry::MakeVertex(-halfWidth, 0.0f,  halfDepth, extent, params);

        std::vector<Vertex3D> vertices;
        Geometry::AppendQuad(vertices, a, b, c, d);
        return vertices;
    }
}
