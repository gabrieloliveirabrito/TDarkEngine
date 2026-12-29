#include <CoreApi.h>
#include <Math/Matrix4x4.h>
#include <Math/Vector2.h>
#include <Primitives/Primitive.h>
#include <Rendering/BackendFactory.h>
#include <Rendering/BackendType.h>
#include <Rendering/IRenderBackend.h>
#include <Rendering/TextDraw.h>
#include <Scene/Scene.h>
#include <Timing/TimerManager.h>
#include <SDL2/SDL.h>
#include <algorithm>
#include <chrono>
#include <iostream>
#include <memory>
#include <unordered_map>
#include <vector>

namespace {
    constexpr const char* kCoreVersion = "1.0.0";

    TDarkEngine::Primitives::PrimitiveParams ConvertParams(const TDarkPrimitiveParams* params) {
        TDarkEngine::Primitives::PrimitiveParams result{};
        if (!params) return result;

        result.size = params->size;
        result.width = params->width;
        result.height = params->height;
        result.depth = params->depth;
        result.radius = params->radius;
        result.angleRadians = params->angleRadians;
        result.x = params->x;
        result.y = params->y;
        result.z = params->z;
        result.r = params->r;
        result.g = params->g;
        result.b = params->b;
        result.segments = params->segments;
        result.rings = params->rings;
        result.thickness = params->thickness;
        return result;
    }

    TDarkVector2 ToC(const TDarkEngine::Math::Vector2& value) {
        return {value.x, value.y};
    }

    TDarkEngine::Math::Vector2 FromC(TDarkVector2 value) {
        return {value.x, value.y};
    }

    TDarkVector3 ToC(const TDarkEngine::Math::Vector3& value) {
        return {value.x, value.y, value.z};
    }

    TDarkEngine::Math::Vector3 FromC(TDarkVector3 value) {
        return {value.x, value.y, value.z};
    }

    TDarkQuaternion ToC(const TDarkEngine::Math::Quaternion& value) {
        return {value.x, value.y, value.z, value.w};
    }

    TDarkEngine::Math::Quaternion FromC(TDarkQuaternion value) {
        return {value.x, value.y, value.z, value.w};
    }
}

struct TDarkCoreScene {
    TDarkEngine::Scene::Scene scene;
};

struct TDarkCoreRuntime {
    SDL_Window* window = nullptr;
    std::unique_ptr<TDarkEngine::Rendering::IRenderBackend> backend;
    std::unordered_map<TDarkCoreScene*, std::unique_ptr<TDarkCoreScene>> scenes;
    TDarkEngine::Timing::TimerManager timers;
    std::chrono::steady_clock::time_point lastTick = std::chrono::steady_clock::now();
    float totalTime = 0.0f;
    float timeScale = 1.0f;
    bool paused = false;
};

extern "C" {
    const char* tdark_version(void) {
        return kCoreVersion;
    }

    TDarkVector2 tdark_vec2_add(TDarkVector2 left, TDarkVector2 right) {
        return ToC(FromC(left) + FromC(right));
    }

    TDarkVector2 tdark_vec2_sub(TDarkVector2 left, TDarkVector2 right) {
        return ToC(FromC(left) - FromC(right));
    }

    TDarkVector2 tdark_vec2_mul(TDarkVector2 left, TDarkVector2 right) {
        return ToC(FromC(left) * FromC(right));
    }

    TDarkVector2 tdark_vec2_div(TDarkVector2 left, TDarkVector2 right) {
        return ToC(FromC(left) / FromC(right));
    }

    TDarkVector2 tdark_vec2_scale(TDarkVector2 value, float scalar) {
        return ToC(FromC(value) * scalar);
    }

    TDarkVector2 tdark_vec2_divide_scalar(TDarkVector2 value, float scalar) {
        return ToC(FromC(value) / scalar);
    }

    TDarkVector2 tdark_vec2_neg(TDarkVector2 value) {
        return ToC(-FromC(value));
    }

    TDarkVector2 tdark_vec2_norm(TDarkVector2 value) {
        return ToC(FromC(value).Normalized());
    }

    float tdark_vec2_len(TDarkVector2 value) {
        return FromC(value).Length();
    }

    float tdark_vec2_dot(TDarkVector2 left, TDarkVector2 right) {
        return TDarkEngine::Math::Vector2::Dot(FromC(left), FromC(right));
    }

    float tdark_vec2_dist(TDarkVector2 left, TDarkVector2 right) {
        return TDarkEngine::Math::Vector2::Distance(FromC(left), FromC(right));
    }

    TDarkVector3 tdark_vec3_add(TDarkVector3 left, TDarkVector3 right) {
        return ToC(FromC(left) + FromC(right));
    }

    TDarkVector3 tdark_vec3_sub(TDarkVector3 left, TDarkVector3 right) {
        return ToC(FromC(left) - FromC(right));
    }

    TDarkVector3 tdark_vec3_mul(TDarkVector3 left, TDarkVector3 right) {
        return ToC(FromC(left) * FromC(right));
    }

    TDarkVector3 tdark_vec3_div(TDarkVector3 left, TDarkVector3 right) {
        return ToC(FromC(left) / FromC(right));
    }

    TDarkVector3 tdark_vec3_scale(TDarkVector3 value, float scalar) {
        return ToC(FromC(value) * scalar);
    }

    TDarkVector3 tdark_vec3_divide_scalar(TDarkVector3 value, float scalar) {
        return ToC(FromC(value) / scalar);
    }

    TDarkVector3 tdark_vec3_neg(TDarkVector3 value) {
        return ToC(-FromC(value));
    }

    TDarkVector3 tdark_vec3_norm(TDarkVector3 value) {
        return ToC(FromC(value).Normalized());
    }

    TDarkVector3 tdark_vec3_cross(TDarkVector3 left, TDarkVector3 right) {
        return ToC(TDarkEngine::Math::Vector3::Cross(FromC(left), FromC(right)));
    }

    float tdark_vec3_len(TDarkVector3 value) {
        return FromC(value).Length();
    }

    float tdark_vec3_dot(TDarkVector3 left, TDarkVector3 right) {
        return TDarkEngine::Math::Vector3::Dot(FromC(left), FromC(right));
    }

    float tdark_vec3_dist(TDarkVector3 left, TDarkVector3 right) {
        return TDarkEngine::Math::Vector3::Distance(FromC(left), FromC(right));
    }

    TDarkQuaternion tdark_quat_from_axis(
        TDarkVector3 axis,
        float angleRadians) {
        return ToC(TDarkEngine::Math::Quaternion::FromAxisAngle(FromC(axis), angleRadians));
    }

    TDarkQuaternion tdark_quat_from_euler(
        float xDegrees,
        float yDegrees,
        float zDegrees) {
        return ToC(TDarkEngine::Math::Quaternion::FromEulerAnglesDegrees(
            xDegrees, yDegrees, zDegrees));
    }

    TDarkVector3 tdark_quat_to_euler(TDarkQuaternion value) {
        return ToC(FromC(value).ToEulerAnglesDegrees());
    }

    TDarkQuaternion tdark_quat_mul(
        TDarkQuaternion left,
        TDarkQuaternion right) {
        return ToC(FromC(left) * FromC(right));
    }

    TDarkVector3 tdark_quat_rotate_vec(
        TDarkQuaternion rotation,
        TDarkVector3 vector) {
        return ToC(FromC(rotation) * FromC(vector));
    }

    TDarkQuaternion tdark_quat_norm(TDarkQuaternion value) {
        return ToC(FromC(value).Normalized());
    }

    TDarkQuaternion tdark_quat_conj(TDarkQuaternion value) {
        return ToC(FromC(value).Conjugate());
    }

    TDarkQuaternion tdark_quat_inv(TDarkQuaternion value) {
        return ToC(FromC(value).Inverse());
    }

    TDarkQuaternion tdark_quat_slerp(
        TDarkQuaternion from,
        TDarkQuaternion to,
        float t) {
        return ToC(TDarkEngine::Math::Quaternion::Slerp(FromC(from), FromC(to), t));
    }

    float tdark_quat_length(TDarkQuaternion value) {
        return FromC(value).Length();
    }

    float tdark_quat_dot(TDarkQuaternion left, TDarkQuaternion right) {
        return TDarkEngine::Math::Quaternion::Dot(FromC(left), FromC(right));
    }

    int tdark_rt_backend_available(int backendType) {
        using TDarkEngine::Rendering::BackendFactory;
        using TDarkEngine::Rendering::BackendType;

        return BackendFactory::IsAvailable(static_cast<BackendType>(backendType)) ? 1 : 0;
    }

    const char* tdark_rt_backend_name(int backendType) {
        using TDarkEngine::Rendering::BackendFactory;
        using TDarkEngine::Rendering::BackendType;

        return BackendFactory::GetName(static_cast<BackendType>(backendType));
    }

    int tdark_rt_default_backend(void) {
        using TDarkEngine::Rendering::BackendFactory;

        return static_cast<int>(BackendFactory::GetDefaultType());
    }

    TDarkCoreRuntime* tdark_rt_create(
        int backendType,
        const char* title,
        int width,
        int height) {
        using TDarkEngine::Rendering::BackendFactory;
        using TDarkEngine::Rendering::BackendType;

        const BackendType type = static_cast<BackendType>(backendType);
        if (!BackendFactory::IsAvailable(type)) {
            std::cerr << "CoreApi: backend indisponível nesta plataforma." << std::endl;
            return nullptr;
        }

        if (width <= 0) width = 800;
        if (height <= 0) height = 600;

        if (SDL_Init(SDL_INIT_VIDEO) != 0) {
            std::cerr << "CoreApi: SDL_Init failed: " << SDL_GetError() << std::endl;
            return nullptr;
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

        SDL_Window* window = SDL_CreateWindow(
            title ? title : "TDarkEngine",
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            width,
            height,
            windowFlags);
        if (!window) {
            std::cerr << "CoreApi: SDL_CreateWindow failed: " << SDL_GetError() << std::endl;
            SDL_Quit();
            return nullptr;
        }

        std::unique_ptr<TDarkEngine::Rendering::IRenderBackend> backend = BackendFactory::Create(type);
        if (!backend) {
            std::cerr << "CoreApi: falha ao criar backend." << std::endl;
            SDL_DestroyWindow(window);
            SDL_Quit();
            return nullptr;
        }

        backend->SetWindow(window);
        std::vector<const char*> extensions;
        backend->Initialize(extensions);
        if (!backend->IsInitialized()) {
            std::cerr << "CoreApi: falha ao inicializar o backend "
                      << BackendFactory::GetName(type) << "." << std::endl;
            backend->Shutdown();
            SDL_DestroyWindow(window);
            SDL_Quit();
            return nullptr;
        }

        auto* runtime = new TDarkCoreRuntime();
        runtime->window = window;
        runtime->backend = std::move(backend);
        runtime->lastTick = std::chrono::steady_clock::now();
        return runtime;
    }

    TDarkCoreRuntime* tdark_rt_create_offscreen(
        int backendType,
        int width,
        int height) {
        using TDarkEngine::Rendering::BackendFactory;
        using TDarkEngine::Rendering::BackendType;

        const BackendType type = static_cast<BackendType>(backendType);
        if (!BackendFactory::IsAvailable(type)) {
            std::cerr << "CoreApi: backend indisponível nesta plataforma." << std::endl;
            return nullptr;
        }

        if (width <= 0) width = 800;
        if (height <= 0) height = 600;

        if (SDL_Init(SDL_INIT_VIDEO) != 0) {
            std::cerr << "CoreApi: SDL_Init failed: " << SDL_GetError() << std::endl;
            return nullptr;
        }

        Uint32 windowFlags = SDL_WINDOW_SHOWN;
        if (type == BackendType::OpenGL) {
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
            SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
            SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
            windowFlags |= SDL_WINDOW_OPENGL;
        }

        SDL_Window* window = SDL_CreateWindow(
            "TDarkEngine Offscreen",
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            width,
            height,
            windowFlags);
        if (!window) {
            std::cerr << "CoreApi: SDL_CreateWindow failed: " << SDL_GetError() << std::endl;
            SDL_Quit();
            return nullptr;
        }

        std::unique_ptr<TDarkEngine::Rendering::IRenderBackend> backend = BackendFactory::Create(type);
        if (!backend) {
            std::cerr << "CoreApi: falha ao criar backend." << std::endl;
            SDL_DestroyWindow(window);
            SDL_Quit();
            return nullptr;
        }

        backend->SetWindow(window);
        std::vector<const char*> extensions;
        backend->Initialize(extensions);
        if (!backend->IsInitialized()) {
            std::cerr << "CoreApi: falha ao inicializar o backend " << BackendFactory::GetName(type) << "." << std::endl;
            backend->Shutdown();
            SDL_DestroyWindow(window);
            SDL_Quit();
            return nullptr;
        }

        // Esconder a janela após o contexto OpenGL estar criado e vinculado.
        SDL_HideWindow(window);

        auto* runtime = new TDarkCoreRuntime();
        runtime->window = window;
        runtime->backend = std::move(backend);
        runtime->lastTick = std::chrono::steady_clock::now();
        return runtime;
    }

    void tdark_rt_destroy(TDarkCoreRuntime* runtime) {
        if (!runtime) return;

        if (runtime->backend) {
            runtime->backend->Shutdown();
            runtime->backend.reset();
        }
        if (runtime->window) {
            SDL_DestroyWindow(runtime->window);
            runtime->window = nullptr;
        }
        SDL_Quit();
        delete runtime;
    }

    int tdark_rt_poll_events(TDarkCoreRuntime* runtime) {
        if (!runtime) return 0;

        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) return 0;
            if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_CLOSE) return 0;
            if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) return 0;
        }
        return 1;
    }

    void tdark_rt_clear(
        TDarkCoreRuntime* runtime,
        float r,
        float g,
        float b,
        float a) {
        if (!runtime || !runtime->backend) return;

        const float color[4] = { r, g, b, a };
        runtime->backend->Clear(color);
    }

    void tdark_rt_draw_primitive(
        TDarkCoreRuntime* runtime,
        int primitiveType,
        const TDarkPrimitiveParams* params) {
        if (!runtime || !runtime->backend) return;

        using TDarkEngine::Primitives::Primitive;
        using TDarkEngine::Primitives::PrimitiveType;

        const PrimitiveType type = static_cast<PrimitiveType>(primitiveType);
        runtime->backend->DrawPrimitive(Primitive(type, ConvertParams(params)));
    }

    void tdark_rt_draw_primitive_transformed(
        TDarkCoreRuntime* runtime,
        int primitiveType,
        const TDarkPrimitiveParams* params,
        const float* modelMatrix) {
        if (!runtime || !runtime->backend) return;

        using TDarkEngine::Math::Matrix4x4;
        using TDarkEngine::Primitives::Primitive;
        using TDarkEngine::Primitives::PrimitiveType;

        const PrimitiveType type = static_cast<PrimitiveType>(primitiveType);
        const Matrix4x4 transform = modelMatrix
            ? Matrix4x4::FromArray(modelMatrix)
            : Matrix4x4::Identity();
        runtime->backend->DrawPrimitive(
            Primitive(type, ConvertParams(params), transform));
    }

    void tdark_rt_draw_text(
        TDarkCoreRuntime* runtime,
        const char* text,
        float x,
        float y,
        float scale,
        float r,
        float g,
        float b) {
        if (!runtime || !runtime->backend || !text) return;

        TDarkEngine::Rendering::TextDraw draw;
        draw.text = text;
        draw.x = x;
        draw.y = y;
        draw.scale = scale;
        draw.r = r;
        draw.g = g;
        draw.b = b;
        runtime->backend->DrawText(draw);
    }

    void tdark_rt_present(TDarkCoreRuntime* runtime) {
        if (!runtime || !runtime->backend) return;
        runtime->backend->Present();
    }

    int tdark_rt_render_offscreen(
        TDarkCoreRuntime* runtime,
        TDarkCoreScene* scene,
        int width,
        int height,
        unsigned char* outPixels) {
        if (!runtime || !runtime->backend || !outPixels) return 0;
        if (width <= 0 || height <= 0) return 0;

        // Vincula o contexto OpenGL do backend antes de qualquer operação OpenGL.
        runtime->backend->MakeCurrent();

        // Clear o framebuffer com cor de fundo (cinza claro para offscreen).
        const float color[4] = { 0.15f, 0.15f, 0.15f, 1.0f };
        runtime->backend->Clear(color);

        // Renderiza a cena no framebuffer offscreen (acumula primitivas no backend).
        if (scene) {
            scene->scene.Render(*runtime->backend);
        }

        // Desenha as primitivas acumuladas no framebuffer (faz glClear + desenho).
        runtime->backend->Present();

        // Vincula o contexto OpenGL do backend antes de ler pixels.
        runtime->backend->MakeCurrent();

        // Lê pixels do framebuffer através da interface do backend.
        if (!runtime->backend->ReadPixels(width, height, outPixels)) {
            std::cerr << "CoreApi: backend->ReadPixels falhou." << std::endl;
            return 0;
        }

        return 1;
    }

    float tdark_rt_tick(TDarkCoreRuntime* runtime) {
        if (!runtime) return 0.0f;

        const auto now = std::chrono::steady_clock::now();
        float realDelta = std::chrono::duration<float>(now - runtime->lastTick).count();
        runtime->lastTick = now;
        if (realDelta < 0.0f) realDelta = 0.0f;

        const float delta = runtime->paused ? 0.0f : realDelta * runtime->timeScale;
        runtime->totalTime += delta;
        runtime->timers.Update(delta);
        return delta;
    }

    void tdark_rt_set_time_scale(TDarkCoreRuntime* runtime, float timeScale) {
        if (!runtime) return;
        runtime->timeScale = std::max(0.0f, timeScale);
    }

    void tdark_rt_set_paused(TDarkCoreRuntime* runtime, int paused) {
        if (!runtime) return;
        runtime->paused = paused != 0;
    }

    float tdark_rt_get_time(TDarkCoreRuntime* runtime) {
        return runtime ? runtime->totalTime : 0.0f;
    }

    TDarkTimerId tdark_timer_create(
        TDarkCoreRuntime* runtime,
        float durationSeconds,
        int looping) {
        if (!runtime) return 0;
        return runtime->timers.Create(durationSeconds, looping != 0);
    }

    int tdark_timer_destroy(TDarkCoreRuntime* runtime, TDarkTimerId timerId) {
        if (!runtime) return 0;
        return runtime->timers.Destroy(timerId) ? 1 : 0;
    }

    int tdark_timer_reset(TDarkCoreRuntime* runtime, TDarkTimerId timerId) {
        if (!runtime) return 0;
        return runtime->timers.Reset(timerId) ? 1 : 0;
    }

    int tdark_timer_set_paused(
        TDarkCoreRuntime* runtime,
        TDarkTimerId timerId,
        int paused) {
        if (!runtime) return 0;
        return runtime->timers.SetPaused(timerId, paused != 0) ? 1 : 0;
    }

    int tdark_timer_set_looping(
        TDarkCoreRuntime* runtime,
        TDarkTimerId timerId,
        int looping) {
        if (!runtime) return 0;
        return runtime->timers.SetLooping(timerId, looping != 0) ? 1 : 0;
    }

    int tdark_timer_get_info(
        TDarkCoreRuntime* runtime,
        TDarkTimerId timerId,
        TDarkTimerInfo* outInfo) {
        if (!runtime || !outInfo) return 0;
        TDarkEngine::Timing::TimerInfo info;
        if (!runtime->timers.GetInfo(timerId, info)) return 0;
        outInfo->elapsed = info.elapsed;
        outInfo->duration = info.duration;
        outInfo->progress = info.progress;
        outInfo->running = info.running ? 1 : 0;
        outInfo->finished = info.finished ? 1 : 0;
        outInfo->cycles = info.cycles;
        return 1;
    }

    TDarkCoreScene* tdark_scene_create(TDarkCoreRuntime* runtime) {
        if (!runtime) return nullptr;
        auto scene = std::make_unique<TDarkCoreScene>();
        TDarkCoreScene* pointer = scene.get();
        runtime->scenes.emplace(pointer, std::move(scene));
        return pointer;
    }

    void tdark_scene_destroy(TDarkCoreRuntime* runtime, TDarkCoreScene* scene) {
        if (!runtime || !scene) return;
        runtime->scenes.erase(scene);
    }

    TDarkObjectId tdark_scene_create_object(
        TDarkCoreScene* scene,
        TDarkObjectId parentId) {
        if (!scene) return TDarkEngine::Scene::InvalidObjectId;
        return scene->scene.CreateObject(parentId);
    }

    int tdark_scene_destroy_object(TDarkCoreScene* scene, TDarkObjectId objectId) {
        if (!scene) return 0;
        return scene->scene.DestroyObject(objectId) ? 1 : 0;
    }

    int tdark_scene_set_parent(
        TDarkCoreScene* scene,
        TDarkObjectId objectId,
        TDarkObjectId parentId) {
        if (!scene) return 0;
        return scene->scene.SetParent(objectId, parentId) ? 1 : 0;
    }

    int tdark_scene_set_active(
        TDarkCoreScene* scene,
        TDarkObjectId objectId,
        int active) {
        if (!scene) return 0;
        return scene->scene.SetActive(objectId, active != 0) ? 1 : 0;
    }

    int tdark_scene_set_transform(
        TDarkCoreScene* scene,
        TDarkObjectId objectId,
        float positionX,
        float positionY,
        float positionZ,
        float rotationX,
        float rotationY,
        float rotationZ,
        float rotationW,
        float scaleX,
        float scaleY,
        float scaleZ) {
        if (!scene) return 0;
        return scene->scene.SetTransform(
            objectId,
            {positionX, positionY, positionZ},
            {rotationX, rotationY, rotationZ, rotationW},
            {scaleX, scaleY, scaleZ}) ? 1 : 0;
    }

    int tdark_scene_set_renderable(
        TDarkCoreScene* scene,
        TDarkObjectId objectId,
        int primitiveType,
        const TDarkPrimitiveParams* params) {
        if (!scene) return 0;
        using TDarkEngine::Primitives::Primitive;
        using TDarkEngine::Primitives::PrimitiveType;
        const PrimitiveType type = static_cast<PrimitiveType>(primitiveType);
        return scene->scene.SetRenderable(
            objectId,
            Primitive(type, ConvertParams(params))) ? 1 : 0;
    }

    int tdark_scene_clear_renderable(
        TDarkCoreScene* scene,
        TDarkObjectId objectId) {
        if (!scene) return 0;
        return scene->scene.ClearRenderable(objectId) ? 1 : 0;
    }

    int tdark_scene_set_script_ready(
        TDarkCoreScene* scene,
        TDarkObjectId objectId,
        int ready) {
        if (!scene) return 0;
        return scene->scene.SetScriptReady(objectId, ready != 0) ? 1 : 0;
    }

    int tdark_scene_get_world_matrix(
        TDarkCoreScene* scene,
        TDarkObjectId objectId,
        float* outMatrix16) {
        if (!scene || !outMatrix16) return 0;
        TDarkEngine::Math::Matrix4x4 matrix;
        if (!scene->scene.GetWorldMatrix(objectId, matrix)) return 0;
        std::copy(matrix.m, matrix.m + 16, outMatrix16);
        return 1;
    }

    int tdark_scene_get_renderable_count(TDarkCoreScene* scene) {
        if (!scene) return 0;
        return static_cast<int>(scene->scene.GetRenderableCount());
    }

    void tdark_scene_render(TDarkCoreRuntime* runtime, TDarkCoreScene* scene) {
        if (!runtime || !runtime->backend || !scene) return;
        scene->scene.Render(*runtime->backend);
    }

    typedef void (*TDarkLogCallback)(int level, const char* message);
    static TDarkLogCallback g_log_callback = nullptr;
    void tdark_log_callback(TDarkLogCallback callback) {
        g_log_callback = callback;
    }
    void tdark_log(int level, const char* message) {
        if (g_log_callback && message) g_log_callback(level, message);
    }
}
