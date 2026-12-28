#include <Rendering/IRenderBackend.h>
#include <Rendering/VulkanBackend.h>
#include <Rendering/BitmapFont.h>
#include <Rendering/Scene.h>
#include <Rendering/VulkanShaders.h>
#include <vulkan/vulkan.h>
#include <iostream>
#include <cstring>
#include <algorithm>
#include <vector>
#include <string>

#include <SDL2/SDL.h>
#include <SDL2/SDL_vulkan.h>

namespace TDarkEngine::Rendering {
    namespace {
        struct Vertex {
            float x, y, z;
            float r, g, b;
        };

        constexpr uint32_t kMaxVertices = 8192;
        constexpr float kTextScale = 3.0f;

        void CheckVk(VkResult res, const char* msg) {
            if (res != VK_SUCCESS) {
                std::cerr << "Vulkan error (" << res << "): " << msg << std::endl;
            }
        }

        uint32_t FindMemoryType(VkPhysicalDevice physicalDevice, uint32_t typeFilter, VkMemoryPropertyFlags properties) {
            VkPhysicalDeviceMemoryProperties memProperties{};
            vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memProperties);
            for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
                if ((typeFilter & (1u << i)) &&
                    (memProperties.memoryTypes[i].propertyFlags & properties) == properties) {
                    return i;
                }
            }
            return UINT32_MAX;
        }

        VkShaderModule CreateShaderModule(VkDevice device, const uint32_t* code, size_t byteSize) {
            VkShaderModuleCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
            info.codeSize = byteSize;
            info.pCode = code;

            VkShaderModule module = VK_NULL_HANDLE;
            VkResult res = vkCreateShaderModule(device, &info, nullptr, &module);
            CheckVk(res, "vkCreateShaderModule");
            return res == VK_SUCCESS ? module : VK_NULL_HANDLE;
        }
    }

    VulkanBackEnd::VulkanBackEnd() {
    }

    VulkanBackEnd::~VulkanBackEnd() {
        Shutdown();
    }

    void VulkanBackEnd::SetWindow(SDL_Window* win) {
        window = win;
    }

    void VulkanBackEnd::Initialize(const std::vector<const char*>& extensions) {
        if (initialized) return;

        // 1. Extensões da instância (inclui as do SDL)
        std::vector<const char*> instanceExtensions;
        if (window) {
            unsigned int sdlExtCount = 0;
            SDL_Vulkan_GetInstanceExtensions(window, &sdlExtCount, nullptr);
            std::vector<const char*> sdlExts(sdlExtCount);
            SDL_Vulkan_GetInstanceExtensions(window, &sdlExtCount, sdlExts.data());
            instanceExtensions.insert(instanceExtensions.end(), sdlExts.begin(), sdlExts.end());
        }
        for (const char* e : extensions) instanceExtensions.push_back(e);
        supportedExtensions = extensions;

        // 2. Criar instância
        VkApplicationInfo appInfo{};
        appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        appInfo.pApplicationName = "TDarkEngine.Core";
        appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
        appInfo.pEngineName = "TDarkEngine";
        appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
        appInfo.apiVersion = VK_API_VERSION_1_0;

        VkInstanceCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        createInfo.pApplicationInfo = &appInfo;
        createInfo.enabledExtensionCount = static_cast<uint32_t>(instanceExtensions.size());
        createInfo.ppEnabledExtensionNames = instanceExtensions.data();

        VkResult res = vkCreateInstance(&createInfo, nullptr, &instance);
        CheckVk(res, "vkCreateInstance");
        if (res != VK_SUCCESS) return;

        // 3. Surface via SDL
        if (window) {
            if (!SDL_Vulkan_CreateSurface(window, instance, &surface)) {
                std::cerr << "SDL_Vulkan_CreateSurface failed: " << SDL_GetError() << std::endl;
                return;
            }
        }

        // 4. Selecionar physical device
        uint32_t deviceCount = 0;
        vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);
        if (deviceCount == 0) {
            std::cerr << "No Vulkan physical devices found" << std::endl;
            return;
        }
        std::vector<VkPhysicalDevice> devices(deviceCount);
        vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());
        physicalDevice = devices[0];

        // 5. Criar device + queues
        uint32_t queueFamilyCount = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &queueFamilyCount, nullptr);
        std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
        vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &queueFamilyCount, queueFamilies.data());

        uint32_t graphicsFamily = UINT32_MAX;
        for (uint32_t i = 0; i < queueFamilyCount; i++) {
            if (queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) {
                graphicsFamily = i;
                break;
            }
        }

        VkDeviceQueueCreateInfo queueCreateInfo{};
        queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        queueCreateInfo.queueFamilyIndex = graphicsFamily;
        queueCreateInfo.queueCount = 1;
        float queuePriority = 1.0f;
        queueCreateInfo.pQueuePriorities = &queuePriority;

        VkPhysicalDeviceFeatures deviceFeatures{};
        VkDeviceCreateInfo deviceCreateInfo{};
        deviceCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        deviceCreateInfo.queueCreateInfoCount = 1;
        deviceCreateInfo.pQueueCreateInfos = &queueCreateInfo;
        deviceCreateInfo.pEnabledFeatures = &deviceFeatures;
        const char* deviceExts[] = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };
        deviceCreateInfo.enabledExtensionCount = 1;
        deviceCreateInfo.ppEnabledExtensionNames = deviceExts;

        res = vkCreateDevice(physicalDevice, &deviceCreateInfo, nullptr, &device);
        CheckVk(res, "vkCreateDevice");
        if (res != VK_SUCCESS) return;

        vkGetDeviceQueue(device, graphicsFamily, 0, &graphicsQueue);
        presentQueue = graphicsQueue;

        // 6. Swapchain
        VkSurfaceCapabilitiesKHR caps{};
        vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physicalDevice, surface, &caps);

        uint32_t formatCount = 0;
        vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, surface, &formatCount, nullptr);
        std::vector<VkSurfaceFormatKHR> formats(formatCount);
        vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, surface, &formatCount, formats.data());
        VkSurfaceFormatKHR surfaceFormat = formats[0];
        for (auto& f : formats) {
            if (f.format == VK_FORMAT_B8G8R8A8_SRGB && f.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
                surfaceFormat = f;
                break;
            }
        }
        format = surfaceFormat.format;

        uint32_t presentModeCount = 0;
        vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, surface, &presentModeCount, nullptr);
        std::vector<VkPresentModeKHR> presentModes(presentModeCount);
        vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, surface, &presentModeCount, presentModes.data());
        VkPresentModeKHR presentMode = VK_PRESENT_MODE_FIFO_KHR;

        if (caps.currentExtent.width != UINT32_MAX) {
            extent = caps.currentExtent;
        } else {
            int w = 800, h = 600;
            if (window) SDL_GetWindowSize(window, &w, &h);
            extent.width = std::clamp(static_cast<uint32_t>(w), caps.minImageExtent.width, caps.maxImageExtent.width);
            extent.height = std::clamp(static_cast<uint32_t>(h), caps.minImageExtent.height, caps.maxImageExtent.height);
        }

        uint32_t imageCount = caps.minImageCount + 1;
        if (caps.maxImageCount > 0 && imageCount > caps.maxImageCount) imageCount = caps.maxImageCount;

        VkSwapchainCreateInfoKHR swapInfo{};
        swapInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        swapInfo.surface = surface;
        swapInfo.minImageCount = imageCount;
        swapInfo.imageFormat = surfaceFormat.format;
        swapInfo.imageColorSpace = surfaceFormat.colorSpace;
        swapInfo.imageExtent = extent;
        swapInfo.imageArrayLayers = 1;
        swapInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
        swapInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
        swapInfo.preTransform = caps.currentTransform;
        swapInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
        swapInfo.presentMode = presentMode;
        swapInfo.clipped = VK_TRUE;

        res = vkCreateSwapchainKHR(device, &swapInfo, nullptr, &swapchain);
        CheckVk(res, "vkCreateSwapchainKHR");
        if (res != VK_SUCCESS) return;

        uint32_t imgCount = 0;
        vkGetSwapchainImagesKHR(device, swapchain, &imgCount, nullptr);
        images.resize(imgCount);
        vkGetSwapchainImagesKHR(device, swapchain, &imgCount, images.data());

        imageViews.resize(imgCount);
        for (size_t i = 0; i < images.size(); i++) {
            VkImageViewCreateInfo viewInfo{};
            viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
            viewInfo.image = images[i];
            viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
            viewInfo.format = format;
            viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            viewInfo.subresourceRange.levelCount = 1;
            viewInfo.subresourceRange.layerCount = 1;
            vkCreateImageView(device, &viewInfo, nullptr, &imageViews[i]);
        }

        // 7. Render pass
        VkAttachmentDescription colorAttachment{};
        colorAttachment.format = format;
        colorAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
        colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        colorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        colorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        colorAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

        VkAttachmentReference colorRef{};
        colorRef.attachment = 0;
        colorRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

        VkSubpassDescription subpass{};
        subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        subpass.colorAttachmentCount = 1;
        subpass.pColorAttachments = &colorRef;

        VkRenderPassCreateInfo rpInfo{};
        rpInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        rpInfo.attachmentCount = 1;
        rpInfo.pAttachments = &colorAttachment;
        rpInfo.subpassCount = 1;
        rpInfo.pSubpasses = &subpass;
        res = vkCreateRenderPass(device, &rpInfo, nullptr, &renderPass);
        CheckVk(res, "vkCreateRenderPass");
        if (res != VK_SUCCESS) return;

        // 8. Pipeline gráfica (posições já em NDC, cores por vértice)
        VkPipelineLayoutCreateInfo layoutInfo{};
        layoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        res = vkCreatePipelineLayout(device, &layoutInfo, nullptr, &pipelineLayout);
        CheckVk(res, "vkCreatePipelineLayout");
        if (res != VK_SUCCESS) return;

        VkShaderModule vertModule = CreateShaderModule(device, kCubeVertexShaderSpv, sizeof(kCubeVertexShaderSpv));
        VkShaderModule fragModule = CreateShaderModule(device, kCubeFragmentShaderSpv, sizeof(kCubeFragmentShaderSpv));
        if (vertModule == VK_NULL_HANDLE || fragModule == VK_NULL_HANDLE) {
            if (vertModule) vkDestroyShaderModule(device, vertModule, nullptr);
            if (fragModule) vkDestroyShaderModule(device, fragModule, nullptr);
            return;
        }

        VkPipelineShaderStageCreateInfo stages[2]{};
        stages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
        stages[0].module = vertModule;
        stages[0].pName = "main";
        stages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
        stages[1].module = fragModule;
        stages[1].pName = "main";

        VkVertexInputBindingDescription binding{};
        binding.binding = 0;
        binding.stride = sizeof(Vertex);
        binding.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

        VkVertexInputAttributeDescription attributes[2]{};
        attributes[0].location = 0;
        attributes[0].binding = 0;
        attributes[0].format = VK_FORMAT_R32G32B32_SFLOAT;
        attributes[0].offset = 0;
        attributes[1].location = 1;
        attributes[1].binding = 0;
        attributes[1].format = VK_FORMAT_R32G32B32_SFLOAT;
        attributes[1].offset = 12;

        VkPipelineVertexInputStateCreateInfo vertexInput{};
        vertexInput.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
        vertexInput.vertexBindingDescriptionCount = 1;
        vertexInput.pVertexBindingDescriptions = &binding;
        vertexInput.vertexAttributeDescriptionCount = 2;
        vertexInput.pVertexAttributeDescriptions = attributes;

        VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
        inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
        inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

        VkViewport viewport{};
        viewport.x = 0.0f;
        viewport.y = 0.0f;
        viewport.width = static_cast<float>(extent.width);
        viewport.height = static_cast<float>(extent.height);
        viewport.minDepth = 0.0f;
        viewport.maxDepth = 1.0f;

        VkRect2D scissor{};
        scissor.offset = {0, 0};
        scissor.extent = extent;

        VkPipelineViewportStateCreateInfo viewportState{};
        viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        viewportState.viewportCount = 1;
        viewportState.pViewports = &viewport;
        viewportState.scissorCount = 1;
        viewportState.pScissors = &scissor;

        VkPipelineRasterizationStateCreateInfo rasterizer{};
        rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
        rasterizer.cullMode = VK_CULL_MODE_NONE;
        rasterizer.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
        rasterizer.lineWidth = 1.0f;

        VkPipelineMultisampleStateCreateInfo multisampling{};
        multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

        VkPipelineColorBlendAttachmentState colorBlendAttachment{};
        colorBlendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
                                              VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
        colorBlendAttachment.blendEnable = VK_FALSE;

        VkPipelineColorBlendStateCreateInfo colorBlending{};
        colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
        colorBlending.attachmentCount = 1;
        colorBlending.pAttachments = &colorBlendAttachment;

        VkGraphicsPipelineCreateInfo pipelineInfo{};
        pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        pipelineInfo.stageCount = 2;
        pipelineInfo.pStages = stages;
        pipelineInfo.pVertexInputState = &vertexInput;
        pipelineInfo.pInputAssemblyState = &inputAssembly;
        pipelineInfo.pViewportState = &viewportState;
        pipelineInfo.pRasterizationState = &rasterizer;
        pipelineInfo.pMultisampleState = &multisampling;
        pipelineInfo.pColorBlendState = &colorBlending;
        pipelineInfo.layout = pipelineLayout;
        pipelineInfo.renderPass = renderPass;
        pipelineInfo.subpass = 0;

        res = vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &graphicsPipeline);
        CheckVk(res, "vkCreateGraphicsPipelines");
        vkDestroyShaderModule(device, vertModule, nullptr);
        vkDestroyShaderModule(device, fragModule, nullptr);
        if (res != VK_SUCCESS) return;

        // 9. Framebuffers
        framebuffers.resize(imageViews.size());
        for (size_t i = 0; i < imageViews.size(); i++) {
            VkFramebufferCreateInfo fbInfo{};
            fbInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
            fbInfo.renderPass = renderPass;
            fbInfo.attachmentCount = 1;
            fbInfo.pAttachments = &imageViews[i];
            fbInfo.width = extent.width;
            fbInfo.height = extent.height;
            fbInfo.layers = 1;
            vkCreateFramebuffer(device, &fbInfo, nullptr, &framebuffers[i]);
        }

        // 10. Command pool + buffers
        VkCommandPoolCreateInfo poolInfo{};
        poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        poolInfo.queueFamilyIndex = graphicsFamily;
        vkCreateCommandPool(device, &poolInfo, nullptr, &commandPool);

        commandBuffers.resize(framebuffers.size());
        VkCommandBufferAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocInfo.commandPool = commandPool;
        allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        allocInfo.commandBufferCount = static_cast<uint32_t>(commandBuffers.size());
        vkAllocateCommandBuffers(device, &allocInfo, commandBuffers.data());

        // 11. Sync objects
        VkSemaphoreCreateInfo semInfo{};
        semInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
        vkCreateSemaphore(device, &semInfo, nullptr, &imageAvailableSemaphore);
        vkCreateSemaphore(device, &semInfo, nullptr, &renderFinishedSemaphore);

        VkFenceCreateInfo fenceInfo{};
        fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;
        vkCreateFence(device, &fenceInfo, nullptr, &inFlightFence);

        // 12. Vertex buffer dinâmico
        VkBufferCreateInfo bufferInfo{};
        bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        bufferInfo.size = static_cast<VkDeviceSize>(kMaxVertices * sizeof(Vertex));
        bufferInfo.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
        bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        res = vkCreateBuffer(device, &bufferInfo, nullptr, &vertexBuffer);
        CheckVk(res, "vkCreateBuffer");
        if (res != VK_SUCCESS) return;

        VkMemoryRequirements memRequirements{};
        vkGetBufferMemoryRequirements(device, vertexBuffer, &memRequirements);
        uint32_t memoryType = FindMemoryType(physicalDevice, memRequirements.memoryTypeBits,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
        if (memoryType == UINT32_MAX) {
            std::cerr << "No suitable memory type for vertex buffer" << std::endl;
            return;
        }

        VkMemoryAllocateInfo memAllocInfo{};
        memAllocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        memAllocInfo.allocationSize = memRequirements.size;
        memAllocInfo.memoryTypeIndex = memoryType;
        res = vkAllocateMemory(device, &memAllocInfo, nullptr, &vertexBufferMemory);
        CheckVk(res, "vkAllocateMemory");
        if (res != VK_SUCCESS) return;

        vkBindBufferMemory(device, vertexBuffer, vertexBufferMemory, 0);

        initialized = true;

        std::cout << "Vulkan inicializado. Extensão: " << VK_KHR_SWAPCHAIN_EXTENSION_NAME
                  << " | Extensões: " << supportedExtensions.size() << std::endl;
    }

    void VulkanBackEnd::Shutdown() {
        if (!initialized && device == VK_NULL_HANDLE) return;
        if (device != VK_NULL_HANDLE) vkDeviceWaitIdle(device);

        if (vertexBufferMemory) vkFreeMemory(device, vertexBufferMemory, nullptr);
        if (vertexBuffer) vkDestroyBuffer(device, vertexBuffer, nullptr);
        if (inFlightFence) vkDestroyFence(device, inFlightFence, nullptr);
        if (imageAvailableSemaphore) vkDestroySemaphore(device, imageAvailableSemaphore, nullptr);
        if (renderFinishedSemaphore) vkDestroySemaphore(device, renderFinishedSemaphore, nullptr);
        if (commandPool) vkDestroyCommandPool(device, commandPool, nullptr);
        for (auto fb : framebuffers) vkDestroyFramebuffer(device, fb, nullptr);
        if (graphicsPipeline) vkDestroyPipeline(device, graphicsPipeline, nullptr);
        if (pipelineLayout) vkDestroyPipelineLayout(device, pipelineLayout, nullptr);
        if (renderPass) vkDestroyRenderPass(device, renderPass, nullptr);
        for (auto iv : imageViews) vkDestroyImageView(device, iv, nullptr);
        if (swapchain) vkDestroySwapchainKHR(device, swapchain, nullptr);
        if (device) vkDestroyDevice(device, nullptr);
        if (surface) vkDestroySurfaceKHR(instance, surface, nullptr);
        if (instance) vkDestroyInstance(instance, nullptr);

        device = VK_NULL_HANDLE;
        instance = VK_NULL_HANDLE;
        surface = VK_NULL_HANDLE;
        swapchain = VK_NULL_HANDLE;
        renderPass = VK_NULL_HANDLE;
        pipelineLayout = VK_NULL_HANDLE;
        graphicsPipeline = VK_NULL_HANDLE;
        commandPool = VK_NULL_HANDLE;
        vertexBuffer = VK_NULL_HANDLE;
        vertexBufferMemory = VK_NULL_HANDLE;
        inFlightFence = VK_NULL_HANDLE;
        imageAvailableSemaphore = VK_NULL_HANDLE;
        renderFinishedSemaphore = VK_NULL_HANDLE;
        framebuffers.clear();
        imageViews.clear();
        images.clear();
        commandBuffers.clear();
        initialized = false;
    }

    void VulkanBackEnd::Clear(const float color[4]) {
        for (int i = 0; i < 4; i++) clearColor[i] = color ? color[i] : 0.0f;
    }

    void VulkanBackEnd::Draw(const void* vertices, size_t vertexCount) {
        (void)vertices;
        (void)vertexCount;
    }

    void VulkanBackEnd::DrawCube(float angleRadians) {
        cubeAngle = angleRadians;
    }

    void VulkanBackEnd::DrawText(const char* text, float x, float y) {
        overlayText = text ? text : "";
        textX = x;
        textY = y;
    }

    void VulkanBackEnd::Present() {
        if (!initialized || device == VK_NULL_HANDLE) return;

        vkWaitForFences(device, 1, &inFlightFence, VK_TRUE, UINT64_MAX);

        uint32_t imageIndex = 0;
        VkResult res = vkAcquireNextImageKHR(device, swapchain, UINT64_MAX,
            imageAvailableSemaphore, VK_NULL_HANDLE, &imageIndex);
        if (res == VK_ERROR_OUT_OF_DATE_KHR) return;

        vkResetFences(device, 1, &inFlightFence);

        // Monta vértices: cubo + texto de overlay
        std::vector<Vertex> vertices;
        vertices.reserve(kMaxVertices);

        const float aspect = static_cast<float>(extent.width) / static_cast<float>(extent.height);
        const std::vector<Vertex2D> cube = BuildCube2D(cubeAngle, aspect);
        for (const Vertex2D& v : cube) {
            // Em Vulkan o eixo Y do NDC aponta para baixo; inverte para manter a orientação.
            vertices.push_back(Vertex{v.x, -v.y, 0.0f, v.r, v.g, v.b});
        }

        const float widthF = static_cast<float>(extent.width);
        const float heightF = static_cast<float>(extent.height);
        const float advance = (Font::kGlyphWidth + 1) * kTextScale;

        auto appendQuad = [&](float x0, float y0, float x1, float y1, float r, float g, float b) {
            const float left = (x0 / widthF) * 2.0f - 1.0f;
            const float right = (x1 / widthF) * 2.0f - 1.0f;
            const float top = (y0 / heightF) * 2.0f - 1.0f;
            const float bottom = (y1 / heightF) * 2.0f - 1.0f;

            const Vertex quad[6] = {
                {left,  top,    0.0f, r, g, b},
                {right, top,    0.0f, r, g, b},
                {right, bottom, 0.0f, r, g, b},
                {left,  top,    0.0f, r, g, b},
                {right, bottom, 0.0f, r, g, b},
                {left,  bottom, 0.0f, r, g, b}
            };
            for (const Vertex& v : quad) {
                if (vertices.size() < kMaxVertices) vertices.push_back(v);
            }
        };

        float cursorX = textX;
        for (const char* p = overlayText.c_str(); *p; ++p) {
            const uint8_t* glyph = Font::GetGlyph(*p);
            if (glyph) {
                for (int row = 0; row < Font::kGlyphHeight; ++row) {
                    for (int col = 0; col < Font::kGlyphWidth; ++col) {
                        if (!Font::IsPixelOn(glyph, row, col)) continue;
                        const float x0 = cursorX + col * kTextScale;
                        const float y0 = textY + row * kTextScale;
                        appendQuad(x0, y0, x0 + kTextScale, y0 + kTextScale, 1.0f, 1.0f, 1.0f);
                    }
                }
            }
            cursorX += advance;
        }

        if (!vertices.empty()) {
            void* data = nullptr;
            res = vkMapMemory(device, vertexBufferMemory, 0,
                static_cast<VkDeviceSize>(vertices.size() * sizeof(Vertex)), 0, &data);
            if (res == VK_SUCCESS) {
                memcpy(data, vertices.data(), vertices.size() * sizeof(Vertex));
                vkUnmapMemory(device, vertexBufferMemory);
            } else {
                CheckVk(res, "vkMapMemory");
            }
        }

        VkCommandBuffer cmd = commandBuffers[imageIndex];
        vkResetCommandBuffer(cmd, 0);

        VkCommandBufferBeginInfo beginInfo{};
        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        vkBeginCommandBuffer(cmd, &beginInfo);

        VkClearValue clearValue{};
        clearValue.color = {{clearColor[0], clearColor[1], clearColor[2], clearColor[3]}};

        VkRenderPassBeginInfo rpBegin{};
        rpBegin.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        rpBegin.renderPass = renderPass;
        rpBegin.framebuffer = framebuffers[imageIndex];
        rpBegin.renderArea.offset = {0, 0};
        rpBegin.renderArea.extent = extent;
        rpBegin.clearValueCount = 1;
        rpBegin.pClearValues = &clearValue;

        vkCmdBeginRenderPass(cmd, &rpBegin, VK_SUBPASS_CONTENTS_INLINE);
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, graphicsPipeline);

        VkBuffer vertexBuffers[] = {vertexBuffer};
        VkDeviceSize offsets[] = {0};
        vkCmdBindVertexBuffers(cmd, 0, 1, vertexBuffers, offsets);
        vkCmdDraw(cmd, static_cast<uint32_t>(vertices.size()), 1, 0, 0);
        vkCmdEndRenderPass(cmd);
        vkEndCommandBuffer(cmd);

        VkPipelineStageFlags waitStages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };
        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.waitSemaphoreCount = 1;
        submitInfo.pWaitSemaphores = &imageAvailableSemaphore;
        submitInfo.pWaitDstStageMask = waitStages;
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &cmd;
        submitInfo.signalSemaphoreCount = 1;
        submitInfo.pSignalSemaphores = &renderFinishedSemaphore;

        vkQueueSubmit(graphicsQueue, 1, &submitInfo, inFlightFence);

        VkPresentInfoKHR presentInfo{};
        presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
        presentInfo.waitSemaphoreCount = 1;
        presentInfo.pWaitSemaphores = &renderFinishedSemaphore;
        presentInfo.swapchainCount = 1;
        presentInfo.pSwapchains = &swapchain;
        presentInfo.pImageIndices = &imageIndex;

        vkQueuePresentKHR(presentQueue, &presentInfo);
    }

    const char* VulkanBackEnd::GetExtensionName(size_t index) {
        if (index >= supportedExtensions.size()) return nullptr;
        return supportedExtensions[index];
    }

    size_t VulkanBackEnd::GetExtensionCount() {
        return supportedExtensions.size();
    }
}
