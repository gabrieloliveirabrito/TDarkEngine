#include <Rendering/BackendFactory.h>

#include <Rendering/DirectXBackend.h>
#include <Rendering/OpenGLBackend.h>
#include <Rendering/SDLBackend.h>
#include <Rendering/VulkanBackend.h>

namespace TDarkEngine::Rendering {
    std::unique_ptr<IRenderBackend> BackendFactory::Create(BackendType type) {
        switch (type) {
            case BackendType::Vulkan:
                return std::make_unique<VulkanBackEnd>();
            case BackendType::SDL:
                return std::make_unique<SDLBackend>();
            case BackendType::OpenGL:
                return std::make_unique<OpenGLBackend>();
            case BackendType::DirectX:
                return std::make_unique<DirectXBackend>();
        }
        return nullptr;
    }

    BackendType BackendFactory::GetDefaultType() {
        if (IsAvailable(BackendType::Vulkan)) return BackendType::Vulkan;
        if (IsAvailable(BackendType::SDL)) return BackendType::SDL;
        if (IsAvailable(BackendType::OpenGL)) return BackendType::OpenGL;
        if (IsAvailable(BackendType::DirectX)) return BackendType::DirectX;
        return BackendType::Vulkan;
    }

    std::unique_ptr<IRenderBackend> BackendFactory::CreateDefault() {
        return Create(GetDefaultType());
    }

    bool BackendFactory::IsAvailable(BackendType type) {
        switch (type) {
            case BackendType::Vulkan:
                return true;
            case BackendType::SDL:
                return true;
            case BackendType::OpenGL:
                return true;
            case BackendType::DirectX:
#ifdef _WIN32
                return true;
#else
                return false;
#endif
        }
        return false;
    }

    const char* BackendFactory::GetName(BackendType type) {
        switch (type) {
            case BackendType::Vulkan:
                return "Vulkan";
            case BackendType::OpenGL:
                return "OpenGL";
            case BackendType::DirectX:
                return "DirectX";
            case BackendType::SDL:
                return "SDL";
        }
        return "Unknown";
    }
}
