#pragma once

#if defined(_WIN32)
#define TDARK_CORE_API __declspec(dllexport)
#elif defined(__GNUC__)
#define TDARK_CORE_API __attribute__((visibility("default")))
#else
#define TDARK_CORE_API
#endif
