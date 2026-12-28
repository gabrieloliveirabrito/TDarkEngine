#pragma once

#include <stdint.h>

#if defined(_WIN32)
#define TDARK_CORE_API __declspec(dllexport)
#elif defined(__GNUC__)
#define TDARK_CORE_API __attribute__((visibility("default")))
#else
#define TDARK_CORE_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct TDarkCoreRuntime TDarkCoreRuntime;
typedef struct TDarkCoreScene TDarkCoreScene;
typedef uint64_t TDarkObjectId;
typedef uint64_t TDarkTimerId;

typedef struct TDarkVector2 {
    float x;
    float y;
} TDarkVector2;

typedef struct TDarkVector3 {
    float x;
    float y;
    float z;
} TDarkVector3;

typedef struct TDarkQuaternion {
    float x;
    float y;
    float z;
    float w;
} TDarkQuaternion;

typedef struct TDarkTimerInfo {
    float elapsed;
    float duration;
    float progress;
    int running;
    int finished;
    uint64_t cycles;
} TDarkTimerInfo;

typedef struct TDarkPrimitiveParams {
    float size;
    float width;
    float height;
    float depth;
    float radius;
    float angleRadians;
    float x;
    float y;
    float z;
    float r;
    float g;
    float b;
    int segments;
    int rings;
    float thickness;
} TDarkPrimitiveParams;

TDARK_CORE_API const char* tdark_core_version(void);

TDARK_CORE_API TDarkVector2 tdark_core_vector2_add(TDarkVector2 left, TDarkVector2 right);
TDARK_CORE_API TDarkVector2 tdark_core_vector2_subtract(TDarkVector2 left, TDarkVector2 right);
TDARK_CORE_API TDarkVector2 tdark_core_vector2_multiply(TDarkVector2 left, TDarkVector2 right);
TDARK_CORE_API TDarkVector2 tdark_core_vector2_divide(TDarkVector2 left, TDarkVector2 right);
TDARK_CORE_API TDarkVector2 tdark_core_vector2_scale(TDarkVector2 value, float scalar);
TDARK_CORE_API TDarkVector2 tdark_core_vector2_divide_scalar(TDarkVector2 value, float scalar);
TDARK_CORE_API TDarkVector2 tdark_core_vector2_negate(TDarkVector2 value);
TDARK_CORE_API TDarkVector2 tdark_core_vector2_normalize(TDarkVector2 value);
TDARK_CORE_API float tdark_core_vector2_length(TDarkVector2 value);
TDARK_CORE_API float tdark_core_vector2_dot(TDarkVector2 left, TDarkVector2 right);
TDARK_CORE_API float tdark_core_vector2_distance(TDarkVector2 left, TDarkVector2 right);

TDARK_CORE_API TDarkVector3 tdark_core_vector3_add(TDarkVector3 left, TDarkVector3 right);
TDARK_CORE_API TDarkVector3 tdark_core_vector3_subtract(TDarkVector3 left, TDarkVector3 right);
TDARK_CORE_API TDarkVector3 tdark_core_vector3_multiply(TDarkVector3 left, TDarkVector3 right);
TDARK_CORE_API TDarkVector3 tdark_core_vector3_divide(TDarkVector3 left, TDarkVector3 right);
TDARK_CORE_API TDarkVector3 tdark_core_vector3_scale(TDarkVector3 value, float scalar);
TDARK_CORE_API TDarkVector3 tdark_core_vector3_divide_scalar(TDarkVector3 value, float scalar);
TDARK_CORE_API TDarkVector3 tdark_core_vector3_negate(TDarkVector3 value);
TDARK_CORE_API TDarkVector3 tdark_core_vector3_normalize(TDarkVector3 value);
TDARK_CORE_API TDarkVector3 tdark_core_vector3_cross(TDarkVector3 left, TDarkVector3 right);
TDARK_CORE_API float tdark_core_vector3_length(TDarkVector3 value);
TDARK_CORE_API float tdark_core_vector3_dot(TDarkVector3 left, TDarkVector3 right);
TDARK_CORE_API float tdark_core_vector3_distance(TDarkVector3 left, TDarkVector3 right);

TDARK_CORE_API TDarkQuaternion tdark_core_quaternion_from_axis_angle(
    TDarkVector3 axis,
    float angleRadians);
TDARK_CORE_API TDarkQuaternion tdark_core_quaternion_from_euler_degrees(
    float xDegrees,
    float yDegrees,
    float zDegrees);
TDARK_CORE_API TDarkVector3 tdark_core_quaternion_to_euler_degrees(TDarkQuaternion value);
TDARK_CORE_API TDarkQuaternion tdark_core_quaternion_multiply(
    TDarkQuaternion left,
    TDarkQuaternion right);
TDARK_CORE_API TDarkVector3 tdark_core_quaternion_rotate_vector(
    TDarkQuaternion rotation,
    TDarkVector3 vector);
TDARK_CORE_API TDarkQuaternion tdark_core_quaternion_normalize(TDarkQuaternion value);
TDARK_CORE_API TDarkQuaternion tdark_core_quaternion_conjugate(TDarkQuaternion value);
TDARK_CORE_API TDarkQuaternion tdark_core_quaternion_inverse(TDarkQuaternion value);
TDARK_CORE_API TDarkQuaternion tdark_core_quaternion_slerp(
    TDarkQuaternion from,
    TDarkQuaternion to,
    float t);
TDARK_CORE_API float tdark_core_quaternion_length(TDarkQuaternion value);
TDARK_CORE_API float tdark_core_quaternion_dot(TDarkQuaternion left, TDarkQuaternion right);

TDARK_CORE_API int tdark_core_is_backend_available(int backendType);
TDARK_CORE_API const char* tdark_core_get_backend_name(int backendType);
TDARK_CORE_API int tdark_core_get_default_backend_type(void);

TDARK_CORE_API TDarkCoreRuntime* tdark_core_runtime_create(
    int backendType,
    const char* title,
    int width,
    int height);

TDARK_CORE_API TDarkCoreRuntime* tdark_core_runtime_create_offscreen(
    int backendType,
    int width,
    int height);
TDARK_CORE_API void tdark_core_runtime_destroy(TDarkCoreRuntime* runtime);
TDARK_CORE_API int tdark_core_runtime_poll_events(TDarkCoreRuntime* runtime);
TDARK_CORE_API void tdark_core_runtime_clear(
    TDarkCoreRuntime* runtime,
    float r,
    float g,
    float b,
    float a);
TDARK_CORE_API void tdark_core_runtime_draw_primitive(
    TDarkCoreRuntime* runtime,
    int primitiveType,
    const TDarkPrimitiveParams* params);
TDARK_CORE_API void tdark_core_runtime_draw_primitive_transformed(
    TDarkCoreRuntime* runtime,
    int primitiveType,
    const TDarkPrimitiveParams* params,
    const float* modelMatrix);
TDARK_CORE_API void tdark_core_runtime_draw_text(
    TDarkCoreRuntime* runtime,
    const char* text,
    float x,
    float y,
    float scale,
    float r,
    float g,
    float b);
TDARK_CORE_API void tdark_core_runtime_present(TDarkCoreRuntime* runtime);

TDARK_CORE_API int tdark_core_runtime_render_offscreen(
    TDarkCoreRuntime* runtime,
    int width,
    int height,
    unsigned char* outPixels);

TDARK_CORE_API float tdark_core_runtime_tick(TDarkCoreRuntime* runtime);
TDARK_CORE_API void tdark_core_runtime_set_time_scale(
    TDarkCoreRuntime* runtime,
    float timeScale);
TDARK_CORE_API void tdark_core_runtime_set_paused(
    TDarkCoreRuntime* runtime,
    int paused);
TDARK_CORE_API float tdark_core_runtime_get_time(TDarkCoreRuntime* runtime);

TDARK_CORE_API TDarkTimerId tdark_core_timer_create(
    TDarkCoreRuntime* runtime,
    float durationSeconds,
    int looping);
TDARK_CORE_API int tdark_core_timer_destroy(
    TDarkCoreRuntime* runtime,
    TDarkTimerId timerId);
TDARK_CORE_API int tdark_core_timer_reset(
    TDarkCoreRuntime* runtime,
    TDarkTimerId timerId);
TDARK_CORE_API int tdark_core_timer_set_paused(
    TDarkCoreRuntime* runtime,
    TDarkTimerId timerId,
    int paused);
TDARK_CORE_API int tdark_core_timer_set_looping(
    TDarkCoreRuntime* runtime,
    TDarkTimerId timerId,
    int looping);
TDARK_CORE_API int tdark_core_timer_get_info(
    TDarkCoreRuntime* runtime,
    TDarkTimerId timerId,
    TDarkTimerInfo* outInfo);

TDARK_CORE_API TDarkCoreScene* tdark_core_scene_create(TDarkCoreRuntime* runtime);
TDARK_CORE_API void tdark_core_scene_destroy(
    TDarkCoreRuntime* runtime,
    TDarkCoreScene* scene);
TDARK_CORE_API TDarkObjectId tdark_core_scene_create_object(
    TDarkCoreScene* scene,
    TDarkObjectId parentId);
TDARK_CORE_API int tdark_core_scene_destroy_object(
    TDarkCoreScene* scene,
    TDarkObjectId objectId);
TDARK_CORE_API int tdark_core_scene_set_parent(
    TDarkCoreScene* scene,
    TDarkObjectId objectId,
    TDarkObjectId parentId);
TDARK_CORE_API int tdark_core_scene_set_active(
    TDarkCoreScene* scene,
    TDarkObjectId objectId,
    int active);
TDARK_CORE_API int tdark_core_scene_set_transform(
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
TDARK_CORE_API int tdark_core_scene_set_renderable(
    TDarkCoreScene* scene,
    TDarkObjectId objectId,
    int primitiveType,
    const TDarkPrimitiveParams* params);
TDARK_CORE_API int tdark_core_scene_clear_renderable(
    TDarkCoreScene* scene,
    TDarkObjectId objectId);
TDARK_CORE_API int tdark_core_scene_set_script_ready(
    TDarkCoreScene* scene,
    TDarkObjectId objectId,
    int ready);
TDARK_CORE_API int tdark_core_scene_get_world_matrix(
    TDarkCoreScene* scene,
    TDarkObjectId objectId,
    float* outMatrix16);
TDARK_CORE_API int tdark_core_scene_get_renderable_count(TDarkCoreScene* scene);
TDARK_CORE_API void tdark_core_scene_render(
    TDarkCoreRuntime* runtime,
    TDarkCoreScene* scene);

#ifdef __cplusplus
}
#endif
