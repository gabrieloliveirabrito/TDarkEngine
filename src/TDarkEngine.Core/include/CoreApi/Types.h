#pragma once

#include <stdint.h>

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
