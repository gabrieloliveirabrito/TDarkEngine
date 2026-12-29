#pragma once

#include <CoreApi/Export.h>
#include <CoreApi/Types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---------- Timer ---------- */
TDARK_CORE_API TDarkTimerId tdark_timer_create(
    TDarkCoreRuntime* runtime,
    float durationSeconds,
    int looping);
TDARK_CORE_API int tdark_timer_destroy(
    TDarkCoreRuntime* runtime,
    TDarkTimerId timerId);
TDARK_CORE_API int tdark_timer_reset(
    TDarkCoreRuntime* runtime,
    TDarkTimerId timerId);
TDARK_CORE_API int tdark_timer_set_paused(
    TDarkCoreRuntime* runtime,
    TDarkTimerId timerId,
    int paused);
TDARK_CORE_API int tdark_timer_set_looping(
    TDarkCoreRuntime* runtime,
    TDarkTimerId timerId,
    int looping);
TDARK_CORE_API int tdark_timer_get_info(
    TDarkCoreRuntime* runtime,
    TDarkTimerId timerId,
    TDarkTimerInfo* outInfo);

#ifdef __cplusplus
}
#endif
