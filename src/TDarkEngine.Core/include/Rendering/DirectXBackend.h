#pragma once

#include <Primitives/Primitive.h>
#include <Rendering/IRenderBackend.h>
#include <memory>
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
        void DrawPrimitive(const Primitives::Primitive& primitive) override;
        void DrawText(const TextDraw& text) override;
        void Present() override;
        bool ReadPixels(int width, int height, unsigned char* outPixels) override;
        void MakeCurrent() override;

        const char* GetExtensionName(size_t index) override;
        size_t GetExtensionCount() override;

    private:
        SDL_Window* window = nullptr;
        bool initialized = false;
        float clearColor[4] = {0.0f, 0.0f, 0.0f, 1.0f};
        std::vector<Primitives::Primitive> framePrimitives;
        std::vector<TextDraw> frameTexts;
        std::vector<const char*> supportedExtensions;
        std::unique_ptr<DirectXImpl> impl;
    };
}
