#pragma once

#include <string>

namespace TDarkEngine::Rendering {
    // Texto de overlay em pixels da tela. scale é o tamanho de cada pixel do glifo.
    struct TextDraw {
        std::string text;
        float x = 0.0f;
        float y = 0.0f;
        float scale = 3.0f;
        float r = 1.0f;
        float g = 1.0f;
        float b = 1.0f;
    };
}
