#pragma once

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
        virtual void DrawCube(float angleRadians) = 0;
        virtual void DrawText(const char* text, float x, float y) = 0;
        virtual void Present() = 0;

        virtual const char* GetExtensionName(size_t index) = 0;
        virtual size_t GetExtensionCount() = 0;
    };
}
