#pragma once

#include <Primitives/Primitive.h>
#include <Rendering/IRenderBackend.h>
#include <vulkan/vulkan.h>
#include <vector>
#include <memory>

struct SDL_Window;

namespace TDarkEngine::Rendering {
    class VulkanBackEnd : public IRenderBackend {
    public:
        VulkanBackEnd();
        ~VulkanBackEnd() override;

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
        VkInstance instance = VK_NULL_HANDLE;
        VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
        VkDevice device = VK_NULL_HANDLE;
        VkQueue graphicsQueue = VK_NULL_HANDLE;
        VkQueue presentQueue = VK_NULL_HANDLE;
        VkSurfaceKHR surface = VK_NULL_HANDLE;
        VkSwapchainKHR swapchain = VK_NULL_HANDLE;
        VkRenderPass renderPass = VK_NULL_HANDLE;
        VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
        VkPipeline graphicsPipeline = VK_NULL_HANDLE;
        VkCommandPool commandPool = VK_NULL_HANDLE;
        VkBuffer vertexBuffer = VK_NULL_HANDLE;
        VkDeviceMemory vertexBufferMemory = VK_NULL_HANDLE;
        VkSemaphore imageAvailableSemaphore = VK_NULL_HANDLE;
        VkSemaphore renderFinishedSemaphore = VK_NULL_HANDLE;
        VkFence inFlightFence = VK_NULL_HANDLE;
        std::vector<VkImage> images;
        std::vector<VkImageView> imageViews;
        std::vector<VkFramebuffer> framebuffers;
        std::vector<VkCommandBuffer> commandBuffers;
        std::vector<const char*> supportedExtensions;
        VkFormat format = VK_FORMAT_B8G8R8A8_SRGB;
        VkExtent2D extent{800, 600};
        float clearColor[4] = {0.0f, 0.0f, 0.0f, 1.0f};
        uint32_t currentImageIndex = 0;
        std::vector<Primitives::Primitive> framePrimitives;
        std::vector<TextDraw> frameTexts;
        bool framebufferResized = false;
    };
}
