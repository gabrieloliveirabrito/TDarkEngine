#pragma once

#include <Math/Matrix4x4.h>
#include <Math/Quaternion.h>
#include <Math/Vector3.h>

namespace TDarkEngine::Math {
    struct Transform {
        Vector3 position = Vector3::Zero();
        Quaternion rotation = Quaternion::Identity();
        Vector3 scale = Vector3::One();

        Matrix4x4 LocalMatrix() const {
            return Matrix4x4::TRS(position, rotation, scale);
        }
    };
}
