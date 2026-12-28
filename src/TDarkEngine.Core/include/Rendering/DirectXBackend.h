#pragma once

#include <Rendering/IRenderBackend.h>
#include <memory>
#include <string>
#include <vector>

struct SDL_Window;

namespace TDarkEngine::Rendering {
    struct DirectXImpl;

    class DirectXBackend : public IRenderBackend {
    public:
        DirectXBackend();
        ~DirectXBackend() override;

        void SetWindow(SDL_Window* window) override;

        void Initialize(const std::vector<const char*>& extensions) override;
        void Shutdown() override;

        bool IsInitialized() const override { return initialized; }

        void Clear(const float color[4]) override;
        void Draw(const void* vertices, size_t vertexCount) override;
        void DrawCube(float angleRadians) override;
        void DrawText(const char* text, float x, float y) override;
        void Present() override;

        const char* GetExtensionName(size_t index) override;
        size_t GetExtensionCount() override;

    private:
        SDL_Window* window = nullptr;
        bool initialized = false;
        float clearColor[4] = {0.0f, 0.0f, 0.0f, 1.0f};
        float cubeAngle = 0.0f;
        std::string overlayText;
        float textX = 12.0f;
        float textY = 12.0f;
        std::vector<const char*> supportedExtensions;
        std::unique_ptr<DirectXImpl> impl;
    };
}
