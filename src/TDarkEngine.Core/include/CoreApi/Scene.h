#pragma once

#include <CoreApi/Export.h>
#include <CoreApi/Types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---------- Scene ---------- */
TDARK_CORE_API TDarkCoreScene* tdark_scene_create(TDarkCoreRuntime* runtime);
TDARK_CORE_API void tdark_scene_destroy(TDarkCoreRuntime* runtime, TDarkCoreScene* scene);
TDARK_CORE_API TDarkObjectId tdark_scene_create_object(TDarkCoreScene* scene, TDarkObjectId parentId);
TDARK_CORE_API int tdark_scene_destroy_object(TDarkCoreScene* scene, TDarkObjectId objectId);
TDARK_CORE_API int tdark_scene_set_parent(
    TDarkCoreScene* scene,
    TDarkObjectId objectId,
    TDarkObjectId parentId);
TDARK_CORE_API int tdark_scene_set_active(
    TDarkCoreScene* scene,
    TDarkObjectId objectId,
    int active);
TDARK_CORE_API int tdark_scene_set_transform(
    TDarkCoreScene* scene,
    TDarkObjectId objectId,
    float positionX,
    float positionY,
    float positionZ,
    float rotationX,
    float rotationY,
    float rotationZ,
    float rotationW,
    float scaleX,
    float scaleY,
    float scaleZ);
TDARK_CORE_API int tdark_scene_set_renderable(
    TDarkCoreScene* scene,
    TDarkObjectId objectId,
    int primitiveType,
    const TDarkPrimitiveParams* params);
TDARK_CORE_API int tdark_scene_clear_renderable(TDarkCoreScene* scene, TDarkObjectId objectId);
TDARK_CORE_API int tdark_scene_set_script_ready(
    TDarkCoreScene* scene,
    TDarkObjectId objectId,
    int ready);
TDARK_CORE_API int tdark_scene_get_world_matrix(
    TDarkCoreScene* scene,
    TDarkObjectId objectId,
    float* outMatrix16);
TDARK_CORE_API int tdark_scene_get_renderable_count(TDarkCoreScene* scene);
TDARK_CORE_API void tdark_scene_render(
    TDarkCoreRuntime* runtime,
    TDarkCoreScene* scene);

#ifdef __cplusplus
}
#endif
