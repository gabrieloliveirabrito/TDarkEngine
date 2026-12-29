#pragma once

#include <CoreApi/Export.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---------- Log ---------- */
TDARK_CORE_API void tdark_log_callback(void (*callback)(int level, const char* message));
TDARK_CORE_API void tdark_log(int level, const char* message);

#ifdef __cplusplus
}
#endif
