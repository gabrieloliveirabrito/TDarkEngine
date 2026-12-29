#include <Primitives/Primitive.h>
#include <Rendering/BackendFactory.h>
#include <Rendering/BackendType.h>
#include <Rendering/IRenderBackend.h>
#include <SDL2/SDL.h>
#include <chrono>
#include <cstdio>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using TDarkEngine::Primitives::Primitive;
using TDarkEngine::Primitives::PrimitiveParams;
using TDarkEngine::Primitives::PrimitiveType;
using TDarkEngine::Rendering::BackendFactory;
using TDarkEngine::Rendering::BackendType;
using TDarkEngine::Rendering::IRenderBackend;

namespace {
    enum class MenuOption {
        Exit = 0,
        Vulkan = 1,
        SDL = 2,
        OpenGL = 3,
        DirectX = 4,
        Auto = 5
    };
}

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;

    std::cout << "=== TDarkEngine.Core - Backend Selection Example ===" << std::endl;
    std::cout << "\nEscolha o backend de renderização:" << std::endl;
    std::cout << "1. Vulkan" << std::endl;
    std::cout << "2. SDL" << std::endl;
    std::cout << "3. OpenGL" << std::endl;
    std::cout << "4. DirectX" << std::endl;
    std::cout << "5. Auto (Core decide)" << std::endl;
    std::cout << "0. Sair" << std::endl;

    int choice = static_cast<int>(MenuOption::Exit);
    std::cout << "Digite sua escolha: ";
    std::cin >> choice;
    MenuOption option = static_cast<MenuOption>(choice);

    BackendType type = BackendType::Vulkan;
    bool useDefault = false;

    switch (option) {
        case MenuOption::Exit:
            std::cout << "Saindo..." << std::endl;
            return 0;
        case MenuOption::Vulkan:
            type = BackendType::Vulkan;
            break;
        case MenuOption::SDL:
            type = BackendType::SDL;
            break;
        case MenuOption::OpenGL:
            type = BackendType::OpenGL;
            break;
        case MenuOption::DirectX:
            type = BackendType::DirectX;
            break;
        case MenuOption::Auto:
            useDefault = true;
            break;
        default:
            std::cout << "Opção inválida." << std::endl;
            return 1;
    }

    if (useDefault) {
        type = BackendFactory::GetDefaultType();
    }

    if (!BackendFactory::IsAvailable(type)) {
        std::cout << "O backend " << BackendFactory::GetName(type)
                  << " não está disponível nesta plataforma." << std::endl;
        return 0;
    }

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << std::endl;
        return 1;
    }

    Uint32 windowFlags = SDL_WINDOW_SHOWN;
    if (type == BackendType::Vulkan) {
        windowFlags |= SDL_WINDOW_VULKAN;
    } else if (type == BackendType::OpenGL) {
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
        SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
        SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
        windowFlags |= SDL_WINDOW_OPENGL;
    }

    std::string title = std::string("TDarkEngine.Core - ") + BackendFactory::GetName(type);
    SDL_Window* window = SDL_CreateWindow(
        title.c_str(),
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        800, 600,
        windowFlags
    );
    if (!window) {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    std::unique_ptr<IRenderBackend> backend = useDefault
        ? BackendFactory::CreateDefault()
        : BackendFactory::Create(type);

    if (!backend) {
        std::cerr << "Falha ao criar backend." << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    backend->SetWindow(window);

    std::vector<const char*> extensions;
    backend->Initialize(extensions);

    if (!backend->IsInitialized()) {
        std::cerr << "Falha ao inicializar o backend " << BackendFactory::GetName(type) << "!" << std::endl;
        backend.reset();
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    std::cout << "Janela aberta. Feche-a para sair." << std::endl;

    bool running = true;
    float clearColor[4] = { 0.05f, 0.05f, 0.08f, 1.0f };
    float angle = 0.0f;
    int frames = 0;
    float fpsTimer = 0.0f;
    int fps = 0;
    auto lastTime = std::chrono::steady_clock::now();

    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
            if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) running = false;
            if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_CLOSE)
                running = false;
        }

        auto now = std::chrono::steady_clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;

        angle += dt * 1.5f;

        frames++;
        fpsTimer += dt;
        if (fpsTimer >= 0.25f) {
            fps = static_cast<int>(frames / fpsTimer + 0.5f);
            frames = 0;
            fpsTimer = 0.0f;
        }

        char text[64];
        std::snprintf(text, sizeof(text), "FPS: %d", fps);

        backend->Clear(clearColor);

        PrimitiveParams cubeParams{};
        cubeParams.angleRadians = angle;
        backend->DrawPrimitive(Primitive(PrimitiveType::Cube, cubeParams));

        TDarkEngine::Rendering::TextDraw textDraw;
        textDraw.text = text;
        textDraw.x = 12.0f;
        textDraw.y = 12.0f;
        backend->DrawText(textDraw);

        backend->Present();

        SDL_Delay(1);
    }

    backend->Shutdown();
    backend.reset();
    SDL_DestroyWindow(window);
    SDL_Quit();

    std::cout << "Backend finalizado." << std::endl;
    return 0;
}
