#pragma once

#include <Math/Matrix4x4.h>
#include <Math/Quaternion.h>
#include <Math/Transform.h>
#include <Math/Vector3.h>
#include <Primitives/Primitive.h>
#include <cstdint>
#include <unordered_map>
#include <vector>

namespace TDarkEngine::Rendering {
    class IRenderBackend;
}

namespace TDarkEngine::Scene {
    using ObjectId = std::uint64_t;
    constexpr ObjectId InvalidObjectId = 0;

    class Scene {
    public:
        ObjectId CreateObject(ObjectId parent = InvalidObjectId);
        bool DestroyObject(ObjectId id);
        bool SetParent(ObjectId id, ObjectId parent);

        bool SetActive(ObjectId id, bool active);
        bool SetTransform(
            ObjectId id,
            const Math::Vector3& position,
            const Math::Quaternion& rotation,
            const Math::Vector3& scale);

        bool SetRenderable(ObjectId id, const Primitives::Primitive& primitive);
        bool ClearRenderable(ObjectId id);
        bool SetScriptReady(ObjectId id, bool ready);

        bool GetLocalTransform(ObjectId id, Math::Transform& outTransform) const;
        bool GetWorldMatrix(ObjectId id, Math::Matrix4x4& outMatrix);

        std::size_t GetRenderableCount();
        void Render(Rendering::IRenderBackend& backend);

    private:
        struct Object {
            ObjectId id = InvalidObjectId;
            ObjectId parent = InvalidObjectId;
            std::vector<ObjectId> children;

            Math::Transform local;
            Math::Matrix4x4 world = Math::Matrix4x4::Identity();
            bool worldDirty = true;

            bool active = true;
            bool activeInHierarchy = true;

            bool hasRenderer = false;
            Primitives::PrimitiveType primitiveType = Primitives::PrimitiveType::Cube;
            Primitives::PrimitiveParams primitiveParams{};

            bool scriptReady = false;
        };

        Object* Find(ObjectId id);
        const Object* Find(ObjectId id) const;

        void CollectSubtree(ObjectId id, std::vector<ObjectId>& out) const;
        void MarkWorldSubtreeDirty(Object& object);
        void UpdateActiveSubtree(Object& object);
        void EnsureWorldMatrix(Object& object);
        void EnsurePrepared();

        std::unordered_map<ObjectId, Object> objects;
        std::vector<ObjectId> renderSet;
        ObjectId nextId = 1;
        bool renderSetDirty = true;
    };
}
