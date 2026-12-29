#include <Rendering/OpenGLBackend.h>
#include <Primitives/PrimitiveBuilders.h>
#include <CoreApi.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#endif

#include <SDL2/SDL.h>
#include <SDL2/SDL_syswm.h>
#include <cmath>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#include <GL/gl.h>
#elif defined(__linux__)
#include <GL/gl.h>
#include <GL/glx.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <wayland-egl.h>
#endif

namespace TDarkEngine::Rendering {
    namespace {
        constexpr float kPi = 3.1415926535f;
    }

    struct OpenGLImpl {
#if defined(_WIN32)
        HWND hwnd = nullptr;
        HDC deviceContext = nullptr;
        HGLRC glContext = nullptr;
#elif defined(__linux__)
        enum class ContextType {
            Uninitialized,
            Glx,
            Egl
        };

        ContextType contextType = ContextType::Uninitialized;
        Display* xDisplay = nullptr;
        Window xWindow = 0;
        GLXContext glxContext = nullptr;
        EGLDisplay eglDisplay = EGL_NO_DISPLAY;
        EGLSurface eglSurface = EGL_NO_SURFACE;
        EGLContext eglContext = EGL_NO_CONTEXT;
        wl_egl_window* eglWindow = nullptr;
        int width = 0;
        int height = 0;
#endif
    };

    OpenGLBackend::OpenGLBackend() {
    }

    OpenGLBackend::~OpenGLBackend() {
        Shutdown();
    }

    void OpenGLBackend::SetWindow(SDL_Window* win) {
        window = win;
    }

    void OpenGLBackend::Initialize(const std::vector<const char*>& extensions) {
        if (initialized) return;

        supportedExtensions = extensions;

        if (!window) {
            std::cerr << "OpenGLBackend: janela não definida." << std::endl;
            return;
        }

        SDL_SysWMinfo wmInfo;
        SDL_VERSION(&wmInfo.version);
        if (!SDL_GetWindowWMInfo(window, &wmInfo)) {
            std::cerr << "OpenGLBackend: falha ao obter informações nativas da janela: "
                      << SDL_GetError() << std::endl;
            return;
        }

        impl = std::make_unique<OpenGLImpl>();

#if defined(_WIN32)
        if (wmInfo.subsystem != SDL_SYSWM_WINDOWS) {
            std::cerr << "OpenGLBackend: subsistema de janela não suportado no Windows." << std::endl;
            impl.reset();
            return;
        }

        impl->hwnd = wmInfo.info.win.window;
        impl->deviceContext = GetDC(impl->hwnd);
        if (!impl->deviceContext) {
            std::cerr << "OpenGLBackend: falha ao obter device context (WGL)." << std::endl;
            impl.reset();
            return;
        }

        PIXELFORMATDESCRIPTOR pfd{};
        pfd.nSize = sizeof(pfd);
        pfd.nVersion = 1;
        pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
        pfd.iPixelType = PFD_TYPE_RGBA;
        pfd.cColorBits = 32;
        pfd.cDepthBits = 24;
        pfd.iLayerType = PFD_MAIN_PLANE;

        const int pixelFormat = ChoosePixelFormat(impl->deviceContext, &pfd);
        if (pixelFormat == 0 || !SetPixelFormat(impl->deviceContext, pixelFormat, &pfd)) {
            std::cerr << "OpenGLBackend: falha ao configurar pixel format (WGL)." << std::endl;
            ReleaseDC(impl->hwnd, impl->deviceContext);
            impl.reset();
            return;
        }

        impl->glContext = wglCreateContext(impl->deviceContext);
        if (!impl->glContext || !wglMakeCurrent(impl->deviceContext, impl->glContext)) {
            std::cerr << "OpenGLBackend: falha ao criar/ativar contexto OpenGL (WGL)." << std::endl;
            if (impl->glContext) wglDeleteContext(impl->glContext);
            ReleaseDC(impl->hwnd, impl->deviceContext);
            impl.reset();
            return;
        }

        using SwapIntervalProc = BOOL (WINAPI*)(int);
        auto swapInterval = reinterpret_cast<SwapIntervalProc>(wglGetProcAddress("wglSwapIntervalEXT"));
        if (swapInterval) swapInterval(1);

#elif defined(__linux__)
        if (wmInfo.subsystem == SDL_SYSWM_X11) {
            impl->xDisplay = wmInfo.info.x11.display;
            impl->xWindow = wmInfo.info.x11.window;

            XWindowAttributes attributes{};
            if (!XGetWindowAttributes(impl->xDisplay, impl->xWindow, &attributes)) {
                std::cerr << "OpenGLBackend: falha ao obter atributos da janela X11." << std::endl;
                impl.reset();
                return;
            }

            XVisualInfo visualTemplate{};
            visualTemplate.visualid = XVisualIDFromVisual(attributes.visual);
            int visualCount = 0;
            XVisualInfo* visualInfo = XGetVisualInfo(impl->xDisplay, VisualIDMask, &visualTemplate, &visualCount);
            if (!visualInfo || visualCount == 0) {
                if (visualInfo) XFree(visualInfo);
                std::cerr << "OpenGLBackend: falha ao obter visual X11 para o contexto GLX." << std::endl;
                impl.reset();
                return;
            }

            impl->glxContext = glXCreateContext(impl->xDisplay, visualInfo, nullptr, True);
            XFree(visualInfo);
            if (!impl->glxContext || !glXMakeCurrent(impl->xDisplay, impl->xWindow, impl->glxContext)) {
                std::cerr << "OpenGLBackend: falha ao criar/ativar contexto GLX." << std::endl;
                if (impl->glxContext) glXDestroyContext(impl->xDisplay, impl->glxContext);
                impl.reset();
                return;
            }

            impl->contextType = OpenGLImpl::ContextType::Glx;

            using SwapIntervalExtProc = void (*)(Display*, GLXDrawable, int);
            auto swapIntervalExt = reinterpret_cast<SwapIntervalExtProc>(
                glXGetProcAddressARB(reinterpret_cast<const GLubyte*>("glXSwapIntervalEXT")));
            if (swapIntervalExt) {
                swapIntervalExt(impl->xDisplay, impl->xWindow, 1);
            } else {
                using SwapIntervalMesaProc = int (*)(unsigned int);
                auto swapIntervalMesa = reinterpret_cast<SwapIntervalMesaProc>(
                    glXGetProcAddressARB(reinterpret_cast<const GLubyte*>("glXSwapIntervalMESA")));
                if (swapIntervalMesa) {
                    swapIntervalMesa(1);
                } else {
                    using SwapIntervalSgiProc = int (*)(int);
                    auto swapIntervalSgi = reinterpret_cast<SwapIntervalSgiProc>(
                        glXGetProcAddressARB(reinterpret_cast<const GLubyte*>("glXSwapIntervalSGI")));
                    if (swapIntervalSgi) swapIntervalSgi(1);
                }
            }
        } else if (wmInfo.subsystem == SDL_SYSWM_WAYLAND) {
            using GetPlatformDisplayProc = PFNEGLGETPLATFORMDISPLAYEXTPROC;
            auto getPlatformDisplay = reinterpret_cast<GetPlatformDisplayProc>(
                eglGetProcAddress("eglGetPlatformDisplayEXT"));

            if (getPlatformDisplay) {
                impl->eglDisplay = getPlatformDisplay(
                    EGL_PLATFORM_WAYLAND_KHR,
                    wmInfo.info.wl.display,
                    nullptr);
            } else {
                impl->eglDisplay = eglGetDisplay(
                    reinterpret_cast<EGLNativeDisplayType>(wmInfo.info.wl.display));
            }

            if (impl->eglDisplay == EGL_NO_DISPLAY) {
                std::cerr << "OpenGLBackend: falha ao obter display EGL para Wayland." << std::endl;
                impl.reset();
                return;
            }

            EGLint major = 0;
            EGLint minor = 0;
            if (!eglInitialize(impl->eglDisplay, &major, &minor)) {
                std::cerr << "OpenGLBackend: falha ao inicializar EGL." << std::endl;
                impl.reset();
                return;
            }

            if (!eglBindAPI(EGL_OPENGL_API)) {
                std::cerr << "OpenGLBackend: EGL não suporta OpenGL." << std::endl;
                eglTerminate(impl->eglDisplay);
                impl.reset();
                return;
            }

            const EGLint configAttributes[] = {
                EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
                EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT,
                EGL_RED_SIZE, 8,
                EGL_GREEN_SIZE, 8,
                EGL_BLUE_SIZE, 8,
                EGL_DEPTH_SIZE, 24,
                EGL_NONE
            };

            EGLConfig config = nullptr;
            EGLint configCount = 0;
            if (!eglChooseConfig(impl->eglDisplay, configAttributes, &config, 1, &configCount) ||
                configCount == 0) {
                std::cerr << "OpenGLBackend: nenhuma configuração EGL compatível encontrada." << std::endl;
                eglTerminate(impl->eglDisplay);
                impl.reset();
                return;
            }

            if (!wmInfo.info.wl.surface) {
                std::cerr << "OpenGLBackend: janela Wayland sem wl_surface." << std::endl;
                eglTerminate(impl->eglDisplay);
                impl.reset();
                return;
            }

            SDL_GetWindowSize(window, &impl->width, &impl->height);
            impl->eglWindow = wl_egl_window_create(
                wmInfo.info.wl.surface,
                impl->width,
                impl->height);
            if (!impl->eglWindow) {
                std::cerr << "OpenGLBackend: falha ao criar wl_egl_window." << std::endl;
                eglTerminate(impl->eglDisplay);
                impl.reset();
                return;
            }

            impl->eglSurface = eglCreateWindowSurface(
                impl->eglDisplay,
                config,
                reinterpret_cast<EGLNativeWindowType>(impl->eglWindow),
                nullptr);
            if (impl->eglSurface == EGL_NO_SURFACE) {
                std::cerr << "OpenGLBackend: falha ao criar surface EGL." << std::endl;
                wl_egl_window_destroy(impl->eglWindow);
                eglTerminate(impl->eglDisplay);
                impl.reset();
                return;
            }

            const EGLint contextAttributes[] = {
                EGL_CONTEXT_CLIENT_VERSION, 2,
                EGL_NONE
            };
            impl->eglContext = eglCreateContext(
                impl->eglDisplay,
                config,
                EGL_NO_CONTEXT,
                contextAttributes);
            if (impl->eglContext == EGL_NO_CONTEXT ||
                !eglMakeCurrent(impl->eglDisplay, impl->eglSurface, impl->eglSurface, impl->eglContext)) {
                std::cerr << "OpenGLBackend: falha ao criar/ativar contexto EGL." << std::endl;
                if (impl->eglContext != EGL_NO_CONTEXT) eglDestroyContext(impl->eglDisplay, impl->eglContext);
                if (impl->eglSurface != EGL_NO_SURFACE) eglDestroySurface(impl->eglDisplay, impl->eglSurface);
                if (impl->eglWindow) wl_egl_window_destroy(impl->eglWindow);
                eglTerminate(impl->eglDisplay);
                impl.reset();
                return;
            }

            eglSwapInterval(impl->eglDisplay, 1);
            impl->contextType = OpenGLImpl::ContextType::Egl;
        } else {
            std::cerr << "OpenGLBackend: subsistema de janela não suportado no Linux." << std::endl;
            impl.reset();
            return;
        }
#else
        std::cerr << "OpenGLBackend: plataforma não suportada." << std::endl;
        impl.reset();
        return;
#endif

        const GLubyte* version = glGetString(GL_VERSION);
        std::cout << "OpenGL Backend inicializado"
                  << (version ? std::string(": ") + reinterpret_cast<const char*>(version) : std::string())
                  << std::endl;

        initialized = true;
    }

    void OpenGLBackend::Shutdown() {
        if (impl) {
#if defined(_WIN32)
            if (impl->deviceContext && impl->glContext) {
                wglMakeCurrent(nullptr, nullptr);
                wglDeleteContext(impl->glContext);
            }
            if (impl->hwnd && impl->deviceContext) {
                ReleaseDC(impl->hwnd, impl->deviceContext);
            }
#elif defined(__linux__)
            if (impl->contextType == OpenGLImpl::ContextType::Glx) {
                glXMakeCurrent(impl->xDisplay, None, nullptr);
                if (impl->glxContext) glXDestroyContext(impl->xDisplay, impl->glxContext);
            } else if (impl->contextType == OpenGLImpl::ContextType::Egl) {
                eglMakeCurrent(impl->eglDisplay, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
                if (impl->eglContext != EGL_NO_CONTEXT) eglDestroyContext(impl->eglDisplay, impl->eglContext);
                if (impl->eglSurface != EGL_NO_SURFACE) eglDestroySurface(impl->eglDisplay, impl->eglSurface);
                if (impl->eglDisplay != EGL_NO_DISPLAY) eglTerminate(impl->eglDisplay);
                if (impl->eglWindow) wl_egl_window_destroy(impl->eglWindow);
            }
#endif
            impl.reset();
        }
        initialized = false;
    }

    void OpenGLBackend::Clear(const float color[4]) {
        if (color) {
            for (int i = 0; i < 4; i++) clearColor[i] = color[i];
        }
    }

    void OpenGLBackend::Draw(const void* vertices, size_t vertexCount) {
        (void)vertices;
        (void)vertexCount;
    }

    void OpenGLBackend::DrawPrimitive(const Primitives::Primitive& primitive) {
        framePrimitives.push_back(primitive);
    }

    void OpenGLBackend::DrawText(const TextDraw& text) {
        frameTexts.push_back(text);
    }

    void OpenGLBackend::Present() {
        if (!initialized || !window || !impl) return;

        int width = 0;
        int height = 0;
        SDL_GetWindowSize(window, &width, &height);
        if (width <= 0 || height <= 0) return;

        const float aspect = static_cast<float>(width) / static_cast<float>(height);

#if defined(__linux__)
        if (impl->contextType == OpenGLImpl::ContextType::Egl && impl->eglWindow &&
            (width != impl->width || height != impl->height)) {
            wl_egl_window_resize(impl->eglWindow, width, height, 0, 0);
            impl->width = width;
            impl->height = height;
        }
#endif

        glViewport(0, 0, width, height);
        glClearColor(clearColor[0], clearColor[1], clearColor[2], clearColor[3]);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Cubo 3D
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);
        glDisable(GL_CULL_FACE);

        constexpr float fovRadians = 45.0f * kPi / 180.0f;
        constexpr float nearPlane = 0.1f;
        constexpr float farPlane = 100.0f;
        const float top = std::tan(fovRadians * 0.5f) * nearPlane;
        const float right = top * aspect;

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glFrustum(-right, right, -top, top, nearPlane, farPlane);

        glMatrixMode(GL_MODELVIEW);
        for (const Primitives::Primitive& primitive : framePrimitives) {
            glLoadIdentity();
            glTranslatef(0.0f, 0.0f, -3.5f);

            const std::vector<Primitives::Vertex3D> vertices =
                Primitives::BuildPrimitiveVertices(primitive);
            glBegin(GL_TRIANGLES);
            for (const Primitives::Vertex3D& v : vertices) {
                glColor3f(v.r, v.g, v.b);
                glVertex3f(v.x, v.y, v.z);
            }
            glEnd();
        }

        // Texto de overlay em coordenadas de pixel
        glDisable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0.0, static_cast<double>(width), static_cast<double>(height), 0.0, -1.0, 1.0);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        for (const TextDraw& text : frameTexts) {
            const std::vector<Primitives::Vertex2D> textVertices = Primitives::BuildTextTriangles(
                text.text, text.x, text.y, text.scale, text.r, text.g, text.b);

            glBegin(GL_TRIANGLES);
            for (const Primitives::Vertex2D& v : textVertices) {
                glColor3f(v.r, v.g, v.b);
                glVertex2f(v.x, v.y);
            }
            glEnd();
        }

#if defined(_WIN32)
        SwapBuffers(impl->deviceContext);
#elif defined(__linux__)
        if (impl->contextType == OpenGLImpl::ContextType::Glx) {
            glXSwapBuffers(impl->xDisplay, impl->xWindow);
        } else if (impl->contextType == OpenGLImpl::ContextType::Egl) {
            eglSwapBuffers(impl->eglDisplay, impl->eglSurface);
        }
#endif

        framePrimitives.clear();
        frameTexts.clear();
    }

    bool OpenGLBackend::ReadPixels(int width, int height, unsigned char* outPixels) {
        if (!outPixels || width <= 0 || height <= 0) {
            tdark_log(4, "OpenGLBackend::ReadPixels: parâmetros inválidos.");
            return false;
        }

        typedef void (*glPixelStoreiFunc)(int, int);
        glPixelStoreiFunc glPixelStorei = (glPixelStoreiFunc)SDL_GL_GetProcAddress("glPixelStorei");
        if (glPixelStorei) {
            glPixelStorei(0x0D05, 1); // GL_PACK_ALIGNMENT = 1
            glPixelStorei(0x0D02, 0); // GL_PACK_ROW_LENGTH = 0
            glPixelStorei(0x0D03, 0); // GL_PACK_SKIP_ROWS = 0
            glPixelStorei(0x0D04, 0); // GL_PACK_SKIP_PIXELS = 0
        }

        typedef void (*glBindBufferFunc)(int, int);
        glBindBufferFunc glBindBuffer = (glBindBufferFunc)SDL_GL_GetProcAddress("glBindBuffer");
        if (glBindBuffer) {
            glBindBuffer(0x88EB, 0); // GL_PIXEL_PACK_BUFFER = 0
        }

        // Garante que todo o rendering foi concluído antes de ler pixels.
        typedef void (*glFinishFunc)(void);
        glFinishFunc glFinish = (glFinishFunc)SDL_GL_GetProcAddress("glFinish");
        if (glFinish) glFinish();

        typedef void (*glReadPixelsFunc)(int, int, int, int, unsigned int, unsigned int, void*);
        glReadPixelsFunc glReadPixels = (glReadPixelsFunc)SDL_GL_GetProcAddress("glReadPixels");
        if (!glReadPixels) {
            tdark_log(4, "OpenGLBackend::ReadPixels: glReadPixels não disponível.");
            return false;
        }

        glReadPixels(0, 0, width, height, 0x1908, 0x1401, outPixels); // GL_RGBA, GL_UNSIGNED_BYTE

        // Inverte verticalmente (OpenGL é bottom-up)
        std::vector<unsigned char> row(width * 4);
        for (int y = 0; y < height / 2; y++) {
            unsigned char* top = outPixels + y * width * 4;
            unsigned char* bottom = outPixels + (height - 1 - y) * width * 4;
            std::memcpy(row.data(), top, width * 4);
            std::memcpy(top, bottom, width * 4);
            std::memcpy(bottom, row.data(), width * 4);
        }

        return true;
    }

    void OpenGLBackend::MakeCurrent() {
        if (!initialized || !impl) return;

#if defined(_WIN32)
        if (impl->deviceContext && impl->glContext) {
            wglMakeCurrent(impl->deviceContext, impl->glContext);
        }
#elif defined(__linux__)
        if (impl->contextType == OpenGLImpl::ContextType::Glx) {
            glXMakeCurrent(impl->xDisplay, impl->xWindow, impl->glxContext);
        } else if (impl->contextType == OpenGLImpl::ContextType::Egl) {
            eglMakeCurrent(impl->eglDisplay, impl->eglSurface, impl->eglSurface, impl->eglContext);
        }
#endif
    }

    const char* OpenGLBackend::GetExtensionName(size_t index) {
        if (index >= supportedExtensions.size()) return nullptr;
        return supportedExtensions[index];
    }

    size_t OpenGLBackend::GetExtensionCount() {
        return supportedExtensions.size();
    }
}
