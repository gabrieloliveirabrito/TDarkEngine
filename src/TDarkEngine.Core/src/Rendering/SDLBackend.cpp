#include <Rendering/SDLBackend.h>
#include <Primitives/PrimitiveBuilders.h>
#include <SDL2/SDL.h>
#include <algorithm>
#include <cstdio>
#include <vector>
#include <CoreApi.h>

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
            tdark_log(4, "SDLBackend: janela não definida.");
            return;
        }

        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
        if (!renderer) {
            renderer = SDL_CreateRenderer(window, -1, 0);
        }

        if (!renderer) {
            char msg[256];
            std::snprintf(msg, sizeof(msg), "SDLBackend: falha ao criar renderer: %s", SDL_GetError());
            tdark_log(4, msg);
            return;
        }

        initialized = true;
        tdark_log(2, "SDL Backend inicializado.");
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

    bool SDLBackend::ReadPixels(int width, int height, unsigned char* outPixels) {
        if (!renderer || !outPixels || width <= 0 || height <= 0) return false;

        int rwidth = 0;
        int rheight = 0;
        SDL_GetRendererOutputSize(renderer, &rwidth, &rheight);

        int readW = (width > 0 && width <= rwidth) ? width : rwidth;
        int readH = (height > 0 && height <= rheight) ? height : rheight;

        // SDL_RenderReadPixels retorna RGBA em ordem de byte da máquina (geralmente ABGR em little-endian).
        // Usamos o formato do renderer para leitura.
        SDL_PixelFormatEnum format = SDL_PIXELFORMAT_ARGB8888;
        int pitch = readW * 4;
        std::vector<unsigned char> temp(readW * readH * 4);

        if (SDL_RenderReadPixels(renderer, nullptr, format, temp.data(), pitch) != 0) {
            return false;
        }

        // Converter para RGBA padrão (a ordem de SDL depende da plataforma)
        for (int i = 0; i < readW * readH * 4; i += 4) {
            outPixels[i]     = temp[i + 2]; // R
            outPixels[i + 1] = temp[i + 1]; // G
            outPixels[i + 2] = temp[i];     // B
            outPixels[i + 3] = temp[i + 3]; // A
        }

        // Ajusta se o tamanho pedido for diferente do tamanho do renderer
        if (readW != width || readH != height) {
            for (int y = 0; y < height; y++) {
                int srcY = (y * readH) / height;
                for (int x = 0; x < width; x++) {
                    int srcX = (x * readW) / width;
                    int srcIdx = (srcY * readW + srcX) * 4;
                    int dstIdx = (y * width + x) * 4;
                    outPixels[dstIdx]     = outPixels[srcIdx];
                    outPixels[dstIdx + 1] = outPixels[srcIdx + 1];
                    outPixels[dstIdx + 2] = outPixels[srcIdx + 2];
                    outPixels[dstIdx + 3] = outPixels[srcIdx + 3];
                }
            }
        }

        return true;
    }

    void SDLBackend::MakeCurrent() {
        // SDLRenderer não expõe contexto OpenGL direto; não há o que vincular.
    }

    const char* SDLBackend::GetExtensionName(size_t index) {
        if (index >= supportedExtensions.size()) return nullptr;
        return supportedExtensions[index];
    }

    size_t SDLBackend::GetExtensionCount() {
        return supportedExtensions.size();
    }
}
