#pragma once

#include <Primitives/Primitive.h>
#include <Rendering/TextDraw.h>
#include <cstddef>
#include <memory>
#include <vector>

struct SDL_Window;

namespace TDarkEngine::Rendering {
    class IRenderBackend {
    public:
        virtual ~IRenderBackend() = default;

        virtual void SetWindow(SDL_Window* window) = 0;

        virtual void Initialize(const std::vector<const char*>& extensions) = 0;
        virtual void Shutdown() = 0;

        virtual bool IsInitialized() const = 0;

        virtual void Clear(const float color[4]) = 0;
        virtual void Draw(const void* vertices, size_t vertexCount) = 0;
        virtual void DrawPrimitive(const Primitives::Primitive& primitive) = 0;
        virtual void DrawText(const TextDraw& text) = 0;
        virtual void Present() = 0;

        /// <summary>Lê os pixels do framebuffer atual (RGBA, bottom-up) para outPixels (width*height*4 bytes).</summary>
        virtual bool ReadPixels(int width, int height, unsigned char* outPixels) = 0;

        /// <summary>Vincula o contexto OpenGL deste backend como contexto atual.</summary>
        virtual void MakeCurrent() = 0;

        void DrawPrimitive(
            Primitives::PrimitiveType type,
            const Primitives::PrimitiveParams& params = {}) {
            DrawPrimitive(Primitives::Primitive(type, params));
        }

        virtual const char* GetExtensionName(size_t index) = 0;
        virtual size_t GetExtensionCount() = 0;
    };
}
