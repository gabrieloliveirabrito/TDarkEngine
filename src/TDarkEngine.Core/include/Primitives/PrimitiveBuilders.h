#pragma once

#include <Math/Vertex.h>
#include <Primitives/Primitive.h>
#include <string>
#include <vector>

namespace TDarkEngine::Primitives {
    using Math::Vertex2D;
    using Math::Vertex3D;

    std::vector<Vertex3D> BuildCubeVertices(const PrimitiveParams& params);
    std::vector<Vertex3D> BuildCircleVertices(const PrimitiveParams& params);
    std::vector<Vertex3D> BuildRectangleVertices(const PrimitiveParams& params);
    std::vector<Vertex3D> BuildSphereVertices(const PrimitiveParams& params);
    std::vector<Vertex3D> BuildTriangleVertices(const PrimitiveParams& params);
    std::vector<Vertex3D> BuildPyramidVertices(const PrimitiveParams& params);
    std::vector<Vertex3D> BuildPlaneVertices(const PrimitiveParams& params);
    std::vector<Vertex3D> BuildCylinderVertices(const PrimitiveParams& params);
    std::vector<Vertex3D> BuildConeVertices(const PrimitiveParams& params);
    std::vector<Vertex3D> BuildLineVertices(const PrimitiveParams& params);

    std::vector<Vertex2D> BuildTextTriangles(
        const std::string& text,
        float x,
        float y,
        float scale,
        float r,
        float g,
        float b);

    std::vector<Vertex3D> BuildPrimitiveVertices(const Primitive& primitive);
    std::vector<Vertex2D> BuildPrimitive2D(const Primitive& primitive, float aspect);
}
