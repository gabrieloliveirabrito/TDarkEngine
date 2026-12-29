#pragma once

#include <Math/Matrix4x4.h>
#include <Primitives/PrimitiveParams.h>
#include <Primitives/PrimitiveType.h>

namespace TDarkEngine::Primitives {
    struct Primitive {
        PrimitiveType type = PrimitiveType::Cube;
        PrimitiveParams params{};
        Math::Matrix4x4 transform = Math::Matrix4x4::Identity();

        Primitive() = default;

        Primitive(PrimitiveType primitiveType,
                  const PrimitiveParams& primitiveParams = {},
                  const Math::Matrix4x4& modelTransform = Math::Matrix4x4::Identity())
            : type(primitiveType),
              params(primitiveParams),
              transform(modelTransform) {}
    };
}
