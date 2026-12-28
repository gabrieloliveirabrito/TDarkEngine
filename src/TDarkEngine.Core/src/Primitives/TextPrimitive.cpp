#include <Primitives/BitmapFont.h>
#include <Primitives/PrimitiveBuilders.h>

namespace TDarkEngine::Primitives {
    using Math::Vertex2D;

    std::vector<Vertex2D> BuildTextTriangles(
        const std::string& text,
        float x,
        float y,
        float scale,
        float r,
        float g,
        float b) {
        std::vector<Vertex2D> triangles;

        const float advance = (static_cast<float>(Rendering::Font::kGlyphWidth) + 1.0f) * scale;
        float cursorX = x;

        for (const char c : text) {
            const uint8_t* glyph = Rendering::Font::GetGlyph(c);
            if (glyph) {
                for (int row = 0; row < Rendering::Font::kGlyphHeight; ++row) {
                    for (int col = 0; col < Rendering::Font::kGlyphWidth; ++col) {
                        if (!Rendering::Font::IsPixelOn(glyph, row, col)) continue;

                        const float x0 = cursorX + static_cast<float>(col) * scale;
                        const float y0 = y + static_cast<float>(row) * scale;
                        const float x1 = x0 + scale;
                        const float y1 = y0 + scale;

                        triangles.push_back({x0, y0, 0.0f, r, g, b});
                        triangles.push_back({x1, y0, 0.0f, r, g, b});
                        triangles.push_back({x1, y1, 0.0f, r, g, b});
                        triangles.push_back({x0, y0, 0.0f, r, g, b});
                        triangles.push_back({x1, y1, 0.0f, r, g, b});
                        triangles.push_back({x0, y1, 0.0f, r, g, b});
                    }
                }
            }
            cursorX += advance;
        }

        return triangles;
    }
}
