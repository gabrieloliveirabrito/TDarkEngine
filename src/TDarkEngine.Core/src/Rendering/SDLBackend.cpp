#include <Rendering/SDLBackend.h>
#include <Primitives/PrimitiveBuilders.h>
#include <SDL2/SDL.h>
#include <algorithm>
#include <iostream>
#include <vector>

namespace TDarkEngine::Rendering {
    namespace {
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
        framePrimitives.clear();
        frameTexts.clear();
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

    void SDLBackend::DrawPrimitive(const Primitives::Primitive& primitive) {
        framePrimitives.push_back(primitive);
    }

    void SDLBackend::DrawText(const TextDraw& text) {
        frameTexts.push_back(text);
    }

    void SDLBackend::Present() {
        if (!renderer) return;

        int width = 0;
        int height = 0;
        if (window) {
            SDL_GetWindowSize(window, &width, &height);
        }
        const float aspect = (width > 0 && height > 0)
            ? static_cast<float>(width) / static_cast<float>(height)
            : 1.0f;

        for (const Primitives::Primitive& primitive : framePrimitives) {
            const std::vector<Primitives::Vertex2D> projected =
                Primitives::BuildPrimitive2D(primitive, aspect);
            if (projected.empty()) continue;

            std::vector<SDL_Vertex> vertices;
            vertices.reserve(projected.size());
            for (const Primitives::Vertex2D& v : projected) {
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

        for (const TextDraw& text : frameTexts) {
            const std::vector<Primitives::Vertex2D> textVertices = Primitives::BuildTextTriangles(
                text.text, text.x, text.y, text.scale, text.r, text.g, text.b);
            if (textVertices.empty()) continue;

            std::vector<SDL_Vertex> vertices;
            vertices.reserve(textVertices.size());
            for (const Primitives::Vertex2D& v : textVertices) {
                SDL_Vertex vertex{};
                vertex.position.x = v.x;
                vertex.position.y = v.y;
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

        framePrimitives.clear();
        frameTexts.clear();
        SDL_RenderPresent(renderer);
    }

    const char* SDLBackend::GetExtensionName(size_t index) {
        if (index >= supportedExtensions.size()) return nullptr;
        return supportedExtensions[index];
    }

    size_t SDLBackend::GetExtensionCount() {
        return supportedExtensions.size();
    }
}
