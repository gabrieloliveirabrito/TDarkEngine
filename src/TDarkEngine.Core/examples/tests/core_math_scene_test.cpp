#include <Math/Matrix4x4.h>
#include <Math/Quaternion.h>
#include <Math/Vector2.h>
#include <Math/Vector3.h>
#include <Primitives/Primitive.h>
#include <Primitives/PrimitiveBuilders.h>
#include <Scene/Scene.h>
#include <Timing/TimerManager.h>
#include <cassert>
#include <cmath>
#include <iostream>

using namespace TDarkEngine;

int main() {
    const Math::Vector2 vector2{6.0f, 8.0f};
    assert(std::fabs(vector2.Length() - 10.0f) < 1e-5f);
    assert((vector2 / 2.0f).ApproximatelyEquals({3.0f, 4.0f}));
    assert(((vector2 * 2.0f) - Math::Vector2(2.0f, 6.0f))
        .ApproximatelyEquals({10.0f, 10.0f}));

    const Math::Vector3 vector3{1.0f, 2.0f, 3.0f};
    assert(((vector3 + Math::Vector3(1.0f)) * Math::Vector3(2.0f))
        .ApproximatelyEquals({4.0f, 6.0f, 8.0f}));
    assert((vector3 / Math::Vector3(1.0f, 2.0f, 3.0f))
        .ApproximatelyEquals({1.0f, 1.0f, 1.0f}));

    const Math::Quaternion rotation =
        Math::Quaternion::FromAxisAngle({0.0f, 0.0f, 1.0f}, 3.14159265f * 0.5f);
    assert((rotation * Math::Vector3{1.0f, 0.0f, 0.0f})
        .ApproximatelyEquals({0.0f, 1.0f, 0.0f}, 1e-4f));

    const Math::Matrix4x4 matrix =
        Math::Matrix4x4::TRS({10.0f, 0.0f, 0.0f}, rotation, {2.0f, 2.0f, 2.0f});
    assert(matrix.TransformPoint({1.0f, 0.0f, 0.0f})
        .ApproximatelyEquals({10.0f, 2.0f, 0.0f}, 1e-4f));

    const Math::Quaternion halfway = Math::Quaternion::Slerp(
        Math::Quaternion::Identity(), rotation, 0.5f);
    assert((halfway * Math::Vector3{1.0f, 0.0f, 0.0f}).x > 0.7f);

    const Math::Vector3 rotationEuler = rotation.ToEulerAnglesDegrees();
    assert(rotationEuler.ApproximatelyEquals({0.0f, 0.0f, 90.0f}, 1e-3f));

    const auto decorText = Primitives::BuildTextTriangles("Decor", 0.0f, 0.0f, 2.0f, 1.0f, 1.0f, 1.0f);
    assert(!decorText.empty());

    Timing::TimerManager timers;
    const Timing::TimerId once = timers.Create(1.0f, false);
    timers.Update(0.4f);
    Timing::TimerInfo info;
    assert(timers.GetInfo(once, info));
    assert(std::fabs(info.progress - 0.4f) < 1e-4f && info.running && !info.finished);
    timers.Update(0.7f);
    assert(timers.GetInfo(once, info));
    assert(info.finished && !info.running && std::fabs(info.elapsed - 1.0f) < 1e-4f);

    const Timing::TimerId loop = timers.Create(1.0f, true);
    timers.Update(2.5f);
    assert(timers.GetInfo(loop, info));
    assert(info.cycles == 2 && std::fabs(info.elapsed - 0.5f) < 1e-4f && info.running);
    assert(timers.Destroy(loop) && timers.Count() == 1);

    Scene::Scene scene;
    const Scene::ObjectId parent = scene.CreateObject();
    const Scene::ObjectId child = scene.CreateObject(parent);
    assert(scene.SetTransform(
        parent,
        {1.0f, 0.0f, 0.0f},
        Math::Quaternion::FromAxisAngle({0.0f, 1.0f, 0.0f}, 1.5707963f),
        {1.0f, 1.0f, 1.0f}));
    assert(scene.SetTransform(
        child,
        {0.0f, 0.0f, 1.0f},
        Math::Quaternion::Identity(),
        {1.0f, 1.0f, 1.0f}));

    Math::Matrix4x4 world;
    assert(scene.GetWorldMatrix(child, world));
    assert(world.TransformPoint({0.0f, 0.0f, 0.0f})
        .ApproximatelyEquals({2.0f, 0.0f, 0.0f}, 1e-4f));

    const Primitives::Primitive primitive(Primitives::PrimitiveType::Cube);
    assert(scene.SetRenderable(child, primitive));
    assert(scene.GetRenderableCount() == 0);
    assert(scene.SetScriptReady(child, true));
    assert(scene.GetRenderableCount() == 1);
    assert(!scene.SetParent(parent, child));
    assert(scene.SetActive(parent, false));
    assert(scene.GetRenderableCount() == 0);
    assert(scene.SetActive(parent, true));
    assert(scene.GetRenderableCount() == 1);
    assert(scene.DestroyObject(parent));
    assert(scene.GetRenderableCount() == 0);

    std::cout << "Core math/scene tests passed." << std::endl;
    return 0;
}
