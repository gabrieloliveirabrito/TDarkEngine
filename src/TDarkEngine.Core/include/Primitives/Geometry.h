#pragma once

#include <Math/Vertex.h>
#include <Primitives/PrimitiveParams.h>
#include <algorithm>
#include <vector>

namespace TDarkEngine::Primitives::Geometry {
    using Math::Vertex3D;
    using Math::Vertex2D;

    inline float ColorChannel(float value, float extent, float tint) {
        if (extent <= 1e-6f) return tint;
        const float normalized = (value + extent) / (2.0f * extent);
        return std::clamp(normalized, 0.0f, 1.0f) * tint;
    }

    inline Vertex3D MakeVertex(float x, float y, float z, float extent, const PrimitiveParams& params) {
        return Vertex3D{
            x, y, z,
            ColorChannel(x, extent, params.r),
            ColorChannel(y, extent, params.g),
            ColorChannel(z, extent, params.b)
        };
    }

    inline void AppendTriangle(std::vector<Vertex3D>& out,
                               const Vertex3D& a,
                               const Vertex3D& b,
                               const Vertex3D& c) {
        out.push_back(a);
        out.push_back(b);
        out.push_back(c);
    }

    inline void AppendQuad(std::vector<Vertex3D>& out,
                           const Vertex3D& a,
                           const Vertex3D& b,
                           const Vertex3D& c,
                           const Vertex3D& d) {
        AppendTriangle(out, a, b, c);
        AppendTriangle(out, a, c, d);
    }
}
