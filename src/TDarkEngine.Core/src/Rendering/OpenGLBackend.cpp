#include <Rendering/OpenGLBackend.h>
#include <Rendering/BitmapFont.h>
#include <Rendering/Scene.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <cmath>
#include <iostream>

namespace TDarkEngine::Rendering {
    namespace {
        constexpr float kPi = 3.1415926535f;
        constexpr float kTextScale = 3.0f;
    }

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

        glContext = SDL_GL_CreateContext(window);
        if (!glContext) {
            std::cerr << "OpenGLBackend: falha ao criar contexto: " << SDL_GetError() << std::endl;
            return;
        }

        SDL_GL_MakeCurrent(window, glContext);
        SDL_GL_SetSwapInterval(1);

        const GLubyte* version = glGetString(GL_VERSION);
        std::cout << "OpenGL Backend inicializado"
                  << (version ? std::string(": ") + reinterpret_cast<const char*>(version) : std::string())
                  << std::endl;

        initialized = true;
    }

    void OpenGLBackend::Shutdown() {
        if (glContext) {
            SDL_GL_DeleteContext(glContext);
            glContext = nullptr;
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

    void OpenGLBackend::DrawCube(float angleRadians) {
        cubeAngle = angleRadians;
    }

    void OpenGLBackend::DrawText(const char* text, float x, float y) {
        overlayText = text ? text : "";
        textX = x;
        textY = y;
    }

    void OpenGLBackend::Present() {
        if (!initialized || !window) return;

        int width = 0;
        int height = 0;
        SDL_GetWindowSize(window, &width, &height);
        if (width <= 0 || height <= 0) return;

        const float aspect = static_cast<float>(width) / static_cast<float>(height);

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

        const float angleDegrees = cubeAngle * 180.0f / kPi;
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glTranslatef(0.0f, 0.0f, -3.5f);
        glRotatef(angleDegrees, 0.0f, 1.0f, 0.0f);
        glRotatef(angleDegrees * 0.5f, 1.0f, 0.0f, 0.0f);

        const std::array<Vertex3D, 36> cube = CreateCubeVertices();
        glBegin(GL_TRIANGLES);
        for (const Vertex3D& v : cube) {
            glColor3f(v.r, v.g, v.b);
            glVertex3f(v.x, v.y, v.z);
        }
        glEnd();

        // Texto de overlay em coordenadas de pixel
        glDisable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0.0, static_cast<double>(width), static_cast<double>(height), 0.0, -1.0, 1.0);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        glColor3f(1.0f, 1.0f, 1.0f);
        glBegin(GL_QUADS);

        const float advance = (Font::kGlyphWidth + 1) * kTextScale;
        float cursorX = textX;
        for (const char* p = overlayText.c_str(); *p; ++p) {
            const uint8_t* glyph = Font::GetGlyph(*p);
            if (glyph) {
                for (int row = 0; row < Font::kGlyphHeight; ++row) {
                    for (int col = 0; col < Font::kGlyphWidth; ++col) {
                        if (!Font::IsPixelOn(glyph, row, col)) continue;
                        const float x0 = cursorX + col * kTextScale;
                        const float y0 = textY + row * kTextScale;
                        const float x1 = x0 + kTextScale;
                        const float y1 = y0 + kTextScale;
                        glVertex2f(x0, y0);
                        glVertex2f(x1, y0);
                        glVertex2f(x1, y1);
                        glVertex2f(x0, y1);
                    }
                }
            }
            cursorX += advance;
        }
        glEnd();

        SDL_GL_SwapWindow(window);
    }

    const char* OpenGLBackend::GetExtensionName(size_t index) {
        if (index >= supportedExtensions.size()) return nullptr;
        return supportedExtensions[index];
    }

    size_t OpenGLBackend::GetExtensionCount() {
        return supportedExtensions.size();
    }
}
