#include <Scene/Scene.h>
#include <Rendering/IRenderBackend.h>
#include <algorithm>
#include <functional>

namespace TDarkEngine::Scene {
    Scene::Object* Scene::Find(ObjectId id) {
        const auto it = objects.find(id);
        return it == objects.end() ? nullptr : &it->second;
    }

    const Scene::Object* Scene::Find(ObjectId id) const {
        const auto it = objects.find(id);
        return it == objects.end() ? nullptr : &it->second;
    }

    ObjectId Scene::CreateObject(ObjectId parent) {
        if (parent != InvalidObjectId && !Find(parent)) return InvalidObjectId;

        Object object;
        object.id = nextId++;
        object.parent = parent;
        if (parent != InvalidObjectId) {
            Object* parentObject = Find(parent);
            parentObject->children.push_back(object.id);
            object.activeInHierarchy = parentObject->activeInHierarchy && object.active;
        }

        const ObjectId id = object.id;
        objects.emplace(id, std::move(object));
        renderSetDirty = true;
        return id;
    }

    void Scene::CollectSubtree(ObjectId id, std::vector<ObjectId>& out) const {
        const Object* object = Find(id);
        if (!object) return;
        out.push_back(id);
        for (const ObjectId child : object->children) {
            CollectSubtree(child, out);
        }
    }

    bool Scene::DestroyObject(ObjectId id) {
        Object* object = Find(id);
        if (!object) return false;

        if (object->parent != InvalidObjectId) {
            if (Object* parent = Find(object->parent)) {
                auto& children = parent->children;
                children.erase(std::remove(children.begin(), children.end(), id), children.end());
            }
        }

        std::vector<ObjectId> subtree;
        CollectSubtree(id, subtree);
        for (const ObjectId child : subtree) {
            objects.erase(child);
        }
        renderSetDirty = true;
        return true;
    }

    bool Scene::SetParent(ObjectId id, ObjectId parent) {
        if (id == InvalidObjectId || parent == id) return false;

        Object* object = Find(id);
        if (!object) return false;

        if (parent != InvalidObjectId) {
            Object* parentObject = Find(parent);
            if (!parentObject) return false;
            for (Object* ancestor = parentObject; ancestor; ancestor = Find(ancestor->parent)) {
                if (ancestor->id == id) return false;
            }
        }

        if (object->parent != InvalidObjectId) {
            if (Object* oldParent = Find(object->parent)) {
                auto& siblings = oldParent->children;
                siblings.erase(std::remove(siblings.begin(), siblings.end(), id), siblings.end());
            }
        }

        object->parent = parent;
        if (parent != InvalidObjectId) {
            Find(parent)->children.push_back(id);
        }

        MarkWorldSubtreeDirty(*object);
        UpdateActiveSubtree(*object);
        renderSetDirty = true;
        return true;
    }

    void Scene::MarkWorldSubtreeDirty(Object& object) {
        object.worldDirty = true;
        for (const ObjectId childId : object.children) {
            if (Object* child = Find(childId)) {
                MarkWorldSubtreeDirty(*child);
            }
        }
    }

    void Scene::UpdateActiveSubtree(Object& object) {
        const Object* parent = object.parent == InvalidObjectId ? nullptr : Find(object.parent);
        const bool parentActive = parent ? parent->activeInHierarchy : true;
        const bool activeInHierarchy = parentActive && object.active;
        const bool changed = activeInHierarchy != object.activeInHierarchy;
        object.activeInHierarchy = activeInHierarchy;
        if (changed) renderSetDirty = true;
        for (const ObjectId childId : object.children) {
            if (Object* child = Find(childId)) {
                UpdateActiveSubtree(*child);
            }
        }
    }

    bool Scene::SetActive(ObjectId id, bool active) {
        Object* object = Find(id);
        if (!object) return false;
        if (object->active == active) return true;
        object->active = active;
        UpdateActiveSubtree(*object);
        renderSetDirty = true;
        return true;
    }

    bool Scene::SetTransform(
        ObjectId id,
        const Math::Vector3& position,
        const Math::Quaternion& rotation,
        const Math::Vector3& scale) {
        Object* object = Find(id);
        if (!object) return false;

        object->local.position = position;
        object->local.rotation = rotation.Normalized();
        object->local.scale = scale;
        MarkWorldSubtreeDirty(*object);
        return true;
    }

    bool Scene::SetRenderable(ObjectId id, const Primitives::Primitive& primitive) {
        Object* object = Find(id);
        if (!object) return false;

        const bool changed = !object->hasRenderer ||
            object->primitiveType != primitive.type ||
            object->primitiveParams.size != primitive.params.size ||
            object->primitiveParams.width != primitive.params.width ||
            object->primitiveParams.height != primitive.params.height ||
            object->primitiveParams.depth != primitive.params.depth ||
            object->primitiveParams.radius != primitive.params.radius ||
            object->primitiveParams.angleRadians != primitive.params.angleRadians ||
            object->primitiveParams.x != primitive.params.x ||
            object->primitiveParams.y != primitive.params.y ||
            object->primitiveParams.z != primitive.params.z ||
            object->primitiveParams.r != primitive.params.r ||
            object->primitiveParams.g != primitive.params.g ||
            object->primitiveParams.b != primitive.params.b ||
            object->primitiveParams.segments != primitive.params.segments ||
            object->primitiveParams.rings != primitive.params.rings ||
            object->primitiveParams.thickness != primitive.params.thickness;

        object->hasRenderer = true;
        object->primitiveType = primitive.type;
        object->primitiveParams = primitive.params;
        if (changed) renderSetDirty = true;
        return true;
    }

    bool Scene::ClearRenderable(ObjectId id) {
        Object* object = Find(id);
        if (!object) return false;
        if (!object->hasRenderer) return true;
        object->hasRenderer = false;
        renderSetDirty = true;
        return true;
    }

    bool Scene::SetScriptReady(ObjectId id, bool ready) {
        Object* object = Find(id);
        if (!object) return false;
        if (object->scriptReady == ready) return true;
        object->scriptReady = ready;
        renderSetDirty = true;
        return true;
    }

    bool Scene::GetLocalTransform(ObjectId id, Math::Transform& outTransform) const {
        const Object* object = Find(id);
        if (!object) return false;
        outTransform = object->local;
        return true;
    }

    void Scene::EnsureWorldMatrix(Object& object) {
        if (!object.worldDirty) return;

        const Math::Matrix4x4 local = object.local.LocalMatrix();
        if (object.parent != InvalidObjectId) {
            if (Object* parent = Find(object.parent)) {
                EnsureWorldMatrix(*parent);
                object.world = parent->world * local;
            } else {
                object.world = local;
            }
        } else {
            object.world = local;
        }
        object.worldDirty = false;
    }

    bool Scene::GetWorldMatrix(ObjectId id, Math::Matrix4x4& outMatrix) {
        Object* object = Find(id);
        if (!object) return false;
        EnsureWorldMatrix(*object);
        outMatrix = object->world;
        return true;
    }

    void Scene::EnsurePrepared() {
        if (renderSetDirty) {
            renderSet.clear();
            for (auto& entry : objects) {
                Object& object = entry.second;
                if (object.activeInHierarchy && object.hasRenderer && object.scriptReady) {
                    renderSet.push_back(object.id);
                }
            }
            std::sort(renderSet.begin(), renderSet.end());
            renderSetDirty = false;
        }

        for (const ObjectId id : renderSet) {
            if (Object* object = Find(id)) {
                EnsureWorldMatrix(*object);
            }
        }
    }

    std::size_t Scene::GetRenderableCount() {
        EnsurePrepared();
        return renderSet.size();
    }

    void Scene::Render(Rendering::IRenderBackend& backend) {
        EnsurePrepared();
        for (const ObjectId id : renderSet) {
            Object* object = Find(id);
            if (!object) continue;

            Primitives::Primitive primitive(
                object->primitiveType,
                object->primitiveParams,
                object->world);
            backend.DrawPrimitive(primitive);
        }
    }
}
