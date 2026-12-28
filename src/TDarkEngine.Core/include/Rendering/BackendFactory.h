#pragma once

#include <memory>

#include <Rendering/BackendType.h>
#include <Rendering/IRenderBackend.h>

namespace TDarkEngine::Rendering {
    class BackendFactory {
    public:
        static std::unique_ptr<IRenderBackend> Create(BackendType type);
        static std::unique_ptr<IRenderBackend> CreateDefault();
        static BackendType GetDefaultType();
        static bool IsAvailable(BackendType type);
        static const char* GetName(BackendType type);
    };
}
