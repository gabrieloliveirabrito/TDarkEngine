#pragma once

namespace TDarkEngine::Primitives {
    struct PrimitiveParams {
        float size = 1.0f;
        float width = 1.0f;
        float height = 1.0f;
        float depth = 1.0f;
        float radius = 0.5f;
        float angleRadians = 0.0f;
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        float r = 1.0f;
        float g = 1.0f;
        float b = 1.0f;
        int segments = 16;
        int rings = 8;
        float thickness = 0.05f;
    };
}
