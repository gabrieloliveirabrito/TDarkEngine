#include <Primitives/Geometry.h>
#include <Primitives/PrimitiveBuilders.h>

namespace TDarkEngine::Primitives {
    std::vector<Vertex3D> BuildCubeVertices(const PrimitiveParams& params) {
        constexpr float h = 0.5f;
        struct P { float x, y, z; };

        static constexpr P faces[6][4] = {
            // +Z
            {{-h, -h,  h}, { h, -h,  h}, { h,  h,  h}, {-h,  h,  h}},
            // -Z
            {{ h, -h, -h}, {-h, -h, -h}, {-h,  h, -h}, { h,  h, -h}},
            // +X
            {{ h, -h,  h}, { h, -h, -h}, { h,  h, -h}, { h,  h,  h}},
            // -X
            {{-h, -h, -h}, {-h, -h,  h}, {-h,  h,  h}, {-h,  h, -h}},
            // +Y
            {{-h,  h,  h}, { h,  h,  h}, { h,  h, -h}, {-h,  h, -h}},
            // -Y
            {{-h, -h, -h}, { h, -h, -h}, { h, -h,  h}, {-h, -h,  h}}
        };

        static constexpr int order[6] = {0, 1, 2, 0, 2, 3};

        const float extent = h * params.size;
        std::vector<Vertex3D> vertices;
        vertices.reserve(36);

        for (int face = 0; face < 6; ++face) {
            for (int k = 0; k < 6; ++k) {
                const P& p = faces[face][order[k]];
                const float x = p.x * params.size;
                const float y = p.y * params.size;
                const float z = p.z * params.size;
                vertices.push_back(Geometry::MakeVertex(x, y, z, extent, params));
            }
        }

        return vertices;
    }
}
