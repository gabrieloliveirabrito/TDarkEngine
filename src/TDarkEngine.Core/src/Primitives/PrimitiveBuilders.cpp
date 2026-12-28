#include <Primitives/PrimitiveBuilders.h>
#include <algorithm>

namespace TDarkEngine::Primitives {
    namespace {
        using Math::RotateVertex;
        using Math::ProjectVertex;

        std::vector<Vertex3D> BuildLocalVertices(const Primitive& primitive) {
            switch (primitive.type) {
                case PrimitiveType::Cube:
                    return BuildCubeVertices(primitive.params);
                case PrimitiveType::Circle:
                    return BuildCircleVertices(primitive.params);
                case PrimitiveType::Rectangle:
                    return BuildRectangleVertices(primitive.params);
                case PrimitiveType::Sphere:
                    return BuildSphereVertices(primitive.params);
                case PrimitiveType::Triangle:
                    return BuildTriangleVertices(primitive.params);
                case PrimitiveType::Pyramid:
                    return BuildPyramidVertices(primitive.params);
                case PrimitiveType::Plane:
                    return BuildPlaneVertices(primitive.params);
                case PrimitiveType::Cylinder:
                    return BuildCylinderVertices(primitive.params);
                case PrimitiveType::Cone:
                    return BuildConeVertices(primitive.params);
                case PrimitiveType::Line:
                    return BuildLineVertices(primitive.params);
            }
            return {};
        }
    }

    std::vector<Vertex3D> BuildPrimitiveVertices(const Primitive& primitive) {
        std::vector<Vertex3D> vertices = BuildLocalVertices(primitive);
        const PrimitiveParams& params = primitive.params;

        for (Vertex3D& vertex : vertices) {
            Vertex3D transformed = RotateVertex(vertex, params.angleRadians);
            transformed.x += params.x;
            transformed.y += params.y;
            transformed.z += params.z;

            const Math::Vector3 modelPoint = primitive.transform.TransformPoint(
                {transformed.x, transformed.y, transformed.z});
            transformed.x = modelPoint.x;
            transformed.y = modelPoint.y;
            transformed.z = modelPoint.z;
            vertex = transformed;
        }

        return vertices;
    }

    std::vector<Vertex2D> BuildPrimitive2D(const Primitive& primitive, float aspect) {
        const std::vector<Vertex3D> vertices = BuildPrimitiveVertices(primitive);

        struct Triangle {
            Vertex3D a;
            Vertex3D b;
            Vertex3D c;
            float depth;
        };

        std::vector<Triangle> triangles;
        triangles.reserve(vertices.size() / 3);

        for (size_t i = 0; i + 2 < vertices.size(); i += 3) {
            const Vertex3D& a = vertices[i];
            const Vertex3D& b = vertices[i + 1];
            const Vertex3D& c = vertices[i + 2];
            triangles.push_back({a, b, c, (a.z + b.z + c.z) / 3.0f});
        }

        std::sort(triangles.begin(), triangles.end(),
            [](const Triangle& lhs, const Triangle& rhs) {
                return lhs.depth < rhs.depth;
            });

        std::vector<Vertex2D> projected;
        projected.reserve(triangles.size() * 3);
        for (const Triangle& triangle : triangles) {
            projected.push_back(ProjectVertex(triangle.a, aspect));
            projected.push_back(ProjectVertex(triangle.b, aspect));
            projected.push_back(ProjectVertex(triangle.c, aspect));
        }

        return projected;
    }
}
