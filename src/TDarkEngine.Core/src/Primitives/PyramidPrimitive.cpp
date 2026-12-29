#include <Primitives/Geometry.h>
#include <Primitives/PrimitiveBuilders.h>
#include <algorithm>

namespace TDarkEngine::Primitives {
    std::vector<Vertex3D> BuildPyramidVertices(const PrimitiveParams& params) {
        const float halfWidth = params.width * 0.5f;
        const float halfDepth = params.depth * 0.5f;
        const float halfHeight = params.height * 0.5f;
        const float extent = std::max({halfWidth, halfDepth, halfHeight});

        const Vertex3D apex = Geometry::MakeVertex(0.0f, halfHeight, 0.0f, extent, params);
        const Vertex3D b0 = Geometry::MakeVertex(-halfWidth, -halfHeight, -halfDepth, extent, params);
        const Vertex3D b1 = Geometry::MakeVertex( halfWidth, -halfHeight, -halfDepth, extent, params);
        const Vertex3D b2 = Geometry::MakeVertex( halfWidth, -halfHeight,  halfDepth, extent, params);
        const Vertex3D b3 = Geometry::MakeVertex(-halfWidth, -halfHeight,  halfDepth, extent, params);

        std::vector<Vertex3D> vertices;
        vertices.reserve(18);

        Geometry::AppendTriangle(vertices, apex, b0, b1);
        Geometry::AppendTriangle(vertices, apex, b1, b2);
        Geometry::AppendTriangle(vertices, apex, b2, b3);
        Geometry::AppendTriangle(vertices, apex, b3, b0);
        Geometry::AppendQuad(vertices, b0, b1, b2, b3);

        return vertices;
    }
}
