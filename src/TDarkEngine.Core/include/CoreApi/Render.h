#pragma once

#include <CoreApi/Export.h>
#include <CoreApi/Types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---------- Backend ---------- */
TDARK_CORE_API int tdark_rt_backend_available(int backendType);
TDARK_CORE_API const char* tdark_rt_backend_name(int backendType);
TDARK_CORE_API int tdark_rt_default_backend(void);

/* ---------- Runtime ---------- */
TDARK_CORE_API TDarkCoreRuntime* tdark_rt_create(
    int backendType,
    const char* title,
    int width,
    int height);

TDARK_CORE_API TDarkCoreRuntime* tdark_rt_create_offscreen(
    int backendType,
    int width,
    int height);

TDARK_CORE_API TDarkCoreRuntime* tdark_rt_create_offscreen_egl(int width, int height);
TDARK_CORE_API void tdark_rt_destroy(TDarkCoreRuntime* runtime);
TDARK_CORE_API int tdark_rt_poll_events(TDarkCoreRuntime* runtime);
TDARK_CORE_API void tdark_rt_clear(TDarkCoreRuntime* runtime, float r, float g, float b, float a);
TDARK_CORE_API void tdark_rt_draw_primitive(
    TDarkCoreRuntime* runtime,
    int primitiveType,
    const TDarkPrimitiveParams* params);
TDARK_CORE_API void tdark_rt_draw_primitive_transformed(
    TDarkCoreRuntime* runtime,
    int primitiveType,
    const TDarkPrimitiveParams* params,
    const float* modelMatrix);
TDARK_CORE_API void tdark_rt_draw_text(
    TDarkCoreRuntime* runtime,
    const char* text,
    float x,
    float y,
    float scale,
    float r,
    float g,
    float b);
TDARK_CORE_API void tdark_rt_present(TDarkCoreRuntime* runtime);

/* ---------- Offscreen (responsabilidade do C++) ---------- */
TDARK_CORE_API int tdark_rt_render_offscreen(
    TDarkCoreRuntime* runtime,
    TDarkCoreScene* scene,
    int width,
    int height,
    unsigned char* outPixels);

/* ---------- Time ---------- */
TDARK_CORE_API float tdark_rt_tick(TDarkCoreRuntime* runtime);
TDARK_CORE_API void tdark_rt_set_time_scale(TDarkCoreRuntime* runtime, float timeScale);
TDARK_CORE_API void tdark_rt_set_paused(TDarkCoreRuntime* runtime, int paused);
TDARK_CORE_API float tdark_rt_get_time(TDarkCoreRuntime* runtime);

#ifdef __cplusplus
}
#endif
