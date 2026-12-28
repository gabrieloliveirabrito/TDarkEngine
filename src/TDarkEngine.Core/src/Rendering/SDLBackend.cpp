#include <Rendering/SDLBackend.h>
#include <Rendering/BitmapFont.h>
#include <Rendering/Scene.h>
#include <SDL2/SDL.h>
#include <algorithm>
#include <iostream>
#include <vector>

namespace TDarkEngine::Rendering {
    namespace {
        constexpr float kTextScale = 3.0f;

        Uint8 ToByte(float value) {
            return static_cast<Uint8>(std::clamp(value, 0.0f, 1.0f) * 255.0f);
        }
    }

    SDLBackend::SDLBackend() {
    }

    SDLBackend::~SDLBackend() {
        Shutdown();
    }

    void SDLBackend::SetWindow(SDL_Window* win) {
        window = win;
    }

    void SDLBackend::Initialize(const std::vector<const char*>& extensions) {
        if (initialized) return;

        supportedExtensions = extensions;

        if (!window) {
            std::cerr << "SDLBackend: janela não definida." << std::endl;
            return;
        }

        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
        if (!renderer) {
            renderer = SDL_CreateRenderer(window, -1, 0);
        }

        if (!renderer) {
            std::cerr << "SDLBackend: falha ao criar renderer: " << SDL_GetError() << std::endl;
            return;
        }

        initialized = true;
        std::cout << "SDL Backend inicializado." << std::endl;
    }

    void SDLBackend::Shutdown() {
        if (renderer) {
            SDL_DestroyRenderer(renderer);
            renderer = nullptr;
        }
        initialized = false;
    }

    void SDLBackend::Clear(const float color[4]) {
        if (color) {
            for (int i = 0; i < 4; i++) clearColor[i] = color[i];
        }

        if (!renderer) return;

        SDL_SetRenderDrawColor(renderer,
            ToByte(clearColor[0]),
            ToByte(clearColor[1]),
            ToByte(clearColor[2]),
            ToByte(clearColor[3]));
        SDL_RenderClear(renderer);
    }

    void SDLBackend::Draw(const void* vertices, size_t vertexCount) {
        (void)vertices;
        (void)vertexCount;
    }

    void SDLBackend::DrawCube(float angleRadians) {
        if (!renderer || !window) return;

        int width = 0;
        int height = 0;
        SDL_GetWindowSize(window, &width, &height);
        if (width <= 0 || height <= 0) return;

        const float aspect = static_cast<float>(width) / static_cast<float>(height);
        const std::vector<Vertex2D> cube = BuildCube2D(angleRadians, aspect);

        std::vector<SDL_Vertex> vertices;
        vertices.reserve(cube.size());
        for (const Vertex2D& v : cube) {
            SDL_Vertex vertex{};
            vertex.position.x = (v.x * 0.5f + 0.5f) * static_cast<float>(width);
            vertex.position.y = (0.5f - v.y * 0.5f) * static_cast<float>(height);
            vertex.color.r = ToByte(v.r);
            vertex.color.g = ToByte(v.g);
            vertex.color.b = ToByte(v.b);
            vertex.color.a = 255;
            vertex.tex_coord.x = 0.0f;
            vertex.tex_coord.y = 0.0f;
            vertices.push_back(vertex);
        }

        SDL_RenderGeometry(renderer, nullptr, vertices.data(),
            static_cast<int>(vertices.size()), nullptr, 0);
    }

    void SDLBackend::DrawText(const char* text, float x, float y) {
        if (!renderer || !text) return;

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

        const float advance = (Font::kGlyphWidth + 1) * kTextScale;
        float cursorX = x;
        for (const char* p = text; *p; ++p) {
            const uint8_t* glyph = Font::GetGlyph(*p);
            if (glyph) {
                for (int row = 0; row < Font::kGlyphHeight; ++row) {
                    for (int col = 0; col < Font::kGlyphWidth; ++col) {
                        if (!Font::IsPixelOn(glyph, row, col)) continue;
                        SDL_FRect rect{
                            cursorX + col * kTextScale,
                            y + row * kTextScale,
                            kTextScale,
                            kTextScale
                        };
                        SDL_RenderFillRectF(renderer, &rect);
                    }
                }
            }
            cursorX += advance;
        }
    }

    void SDLBackend::Present() {
        if (renderer) SDL_RenderPresent(renderer);
    }

    const char* SDLBackend::GetExtensionName(size_t index) {
        if (index >= supportedExtensions.size()) return nullptr;
        return supportedExtensions[index];
    }

    size_t SDLBackend::GetExtensionCount() {
        return supportedExtensions.size();
    }
}
