#include <Rendering/DirectXBackend.h>
#include <Primitives/PrimitiveBuilders.h>
#include <cstring>
#include <iostream>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <SDL2/SDL.h>
#include <SDL2/SDL_syswm.h>
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#ifdef DrawText
#undef DrawText
#endif
#endif

namespace TDarkEngine::Rendering {
#ifdef _WIN32
    struct DirectXImpl {
        Microsoft::WRL::ComPtr<ID3D11Device> device;
        Microsoft::WRL::ComPtr<ID3D11DeviceContext> context;
        Microsoft::WRL::ComPtr<IDXGISwapChain> swapChain;
        Microsoft::WRL::ComPtr<ID3D11RenderTargetView> renderTarget;
        Microsoft::WRL::ComPtr<ID3D11VertexShader> vertexShader;
        Microsoft::WRL::ComPtr<ID3D11PixelShader> pixelShader;
        Microsoft::WRL::ComPtr<ID3D11InputLayout> inputLayout;
        Microsoft::WRL::ComPtr<ID3D11Buffer> vertexBuffer;
        int width = 800;
        int height = 600;
    };

    namespace {
        struct DxVertex {
            float x, y, z;
            float r, g, b;
        };

        constexpr uint32_t kMaxVertices = 8192;

        bool CompileShader(const char* source, const char* entry, const char* target, ID3DBlob** blob) {
            ID3DBlob* errorBlob = nullptr;
            HRESULT hr = D3DCompile(
                source, strlen(source), nullptr, nullptr, nullptr,
                entry, target, D3DCOMPILE_ENABLE_STRICTNESS, 0, blob, &errorBlob);

            if (FAILED(hr)) {
                if (errorBlob) {
                    std::cerr << "DirectX shader error: "
                              << static_cast<const char*>(errorBlob->GetBufferPointer()) << std::endl;
                    errorBlob->Release();
                }
                return false;
            }
            if (errorBlob) errorBlob->Release();
            return true;
        }
    }
#else
    struct DirectXImpl {};
#endif

    DirectXBackend::DirectXBackend() {
    }

    DirectXBackend::~DirectXBackend() {
        Shutdown();
    }

    void DirectXBackend::SetWindow(SDL_Window* win) {
        window = win;
    }

    void DirectXBackend::Initialize(const std::vector<const char*>& extensions) {
        if (initialized) return;

        supportedExtensions = extensions;

#ifdef _WIN32
        if (!window) {
            std::cerr << "DirectXBackend: janela não definida." << std::endl;
            return;
        }

        SDL_SysWMinfo wmInfo;
        SDL_VERSION(&wmInfo.version);
        if (!SDL_GetWindowWMInfo(window, &wmInfo) || wmInfo.subsystem != SDL_SYSWM_WINDOWS) {
            std::cerr << "DirectXBackend: não foi possível obter HWND da janela SDL." << std::endl;
            return;
        }

        HWND hwnd = wmInfo.info.win.window;
        impl = std::make_unique<DirectXImpl>();
        SDL_GetWindowSize(window, &impl->width, &impl->height);

        DXGI_SWAP_CHAIN_DESC swapDesc{};
        swapDesc.BufferCount = 2;
        swapDesc.BufferDesc.Width = static_cast<UINT>(impl->width);
        swapDesc.BufferDesc.Height = static_cast<UINT>(impl->height);
        swapDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        swapDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        swapDesc.OutputWindow = hwnd;
        swapDesc.SampleDesc.Count = 1;
        swapDesc.Windowed = TRUE;
        swapDesc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

        D3D_FEATURE_LEVEL levels[] = {
            D3D_FEATURE_LEVEL_11_0,
            D3D_FEATURE_LEVEL_10_1,
            D3D_FEATURE_LEVEL_10_0
        };
        D3D_FEATURE_LEVEL featureLevel = D3D_FEATURE_LEVEL_11_0;

        HRESULT hr = D3D11CreateDeviceAndSwapChain(
            nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
            levels, 3, D3D11_SDK_VERSION, &swapDesc,
            impl->swapChain.GetAddressOf(), impl->device.GetAddressOf(),
            &featureLevel, impl->context.GetAddressOf());

        if (FAILED(hr)) {
            // Fallback para WARP (software)
            hr = D3D11CreateDeviceAndSwapChain(
                nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0,
                levels, 3, D3D11_SDK_VERSION, &swapDesc,
                impl->swapChain.GetAddressOf(), impl->device.GetAddressOf(),
                &featureLevel, impl->context.GetAddressOf());
        }

        if (FAILED(hr)) {
            std::cerr << "DirectXBackend: falha ao criar dispositivo D3D11." << std::endl;
            impl.reset();
            return;
        }

        Microsoft::WRL::ComPtr<ID3D11Texture2D> backBuffer;
        hr = impl->swapChain->GetBuffer(0, IID_PPV_ARGS(backBuffer.GetAddressOf()));
        if (FAILED(hr) || FAILED(impl->device->CreateRenderTargetView(backBuffer.Get(), nullptr, impl->renderTarget.GetAddressOf()))) {
            std::cerr << "DirectXBackend: falha ao criar render target." << std::endl;
            impl.reset();
            return;
        }

        const char* vsSource = R"(
            struct VSInput {
                float3 pos : POSITION;
                float3 color : COLOR;
            };
            struct VSOutput {
                float4 pos : SV_POSITION;
                float3 color : COLOR;
            };
            VSOutput main(VSInput input) {
                VSOutput output;
                output.pos = float4(input.pos, 1.0);
                output.color = input.color;
                return output;
            }
        )";

        const char* psSource = R"(
            struct PSInput {
                float4 pos : SV_POSITION;
                float3 color : COLOR;
            };
            float4 main(PSInput input) : SV_TARGET {
                return float4(input.color, 1.0);
            }
        )";

        Microsoft::WRL::ComPtr<ID3DBlob> vsBlob;
        Microsoft::WRL::ComPtr<ID3DBlob> psBlob;
        if (!CompileShader(vsSource, "main", "vs_4_0", vsBlob.GetAddressOf()) ||
            !CompileShader(psSource, "main", "ps_4_0", psBlob.GetAddressOf())) {
            impl.reset();
            return;
        }

        if (FAILED(impl->device->CreateVertexShader(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), nullptr, impl->vertexShader.GetAddressOf())) ||
            FAILED(impl->device->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, impl->pixelShader.GetAddressOf()))) {
            std::cerr << "DirectXBackend: falha ao criar shaders." << std::endl;
            impl.reset();
            return;
        }

        D3D11_INPUT_ELEMENT_DESC layoutElems[] = {
            {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"COLOR", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0}
        };
        if (FAILED(impl->device->CreateInputLayout(layoutElems, 2, vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), impl->inputLayout.GetAddressOf()))) {
            std::cerr << "DirectXBackend: falha ao criar input layout." << std::endl;
            impl.reset();
            return;
        }

        D3D11_BUFFER_DESC bufferDesc{};
        bufferDesc.ByteWidth = kMaxVertices * sizeof(DxVertex);
        bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
        bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        if (FAILED(impl->device->CreateBuffer(&bufferDesc, nullptr, impl->vertexBuffer.GetAddressOf()))) {
            std::cerr << "DirectXBackend: falha ao criar vertex buffer." << std::endl;
            impl.reset();
            return;
        }

        initialized = true;
        std::cout << "DirectX Backend (Direct3D 11) inicializado." << std::endl;
#else
        (void)window;
        std::cerr << "DirectXBackend disponível apenas no Windows." << std::endl;
#endif
    }

    void DirectXBackend::Shutdown() {
#ifdef _WIN32
        if (impl) {
            if (impl->context) {
                impl->context->ClearState();
                impl->context->Flush();
            }
            impl.reset();
        }
#endif
        initialized = false;
    }

    void DirectXBackend::Clear(const float color[4]) {
        if (color) {
            for (int i = 0; i < 4; i++) clearColor[i] = color[i];
        }
    }

    void DirectXBackend::Draw(const void* vertices, size_t vertexCount) {
        (void)vertices;
        (void)vertexCount;
    }

    void DirectXBackend::DrawPrimitive(const Primitives::Primitive& primitive) {
        framePrimitives.push_back(primitive);
    }

    void DirectXBackend::DrawText(const TextDraw& text) {
        frameTexts.push_back(text);
    }

    void DirectXBackend::Present() {
#ifdef _WIN32
        if (!initialized || !impl) return;

        const float widthF = static_cast<float>(impl->width);
        const float heightF = static_cast<float>(impl->height);
        const float aspect = widthF / heightF;

        std::vector<DxVertex> vertices;
        vertices.reserve(kMaxVertices);

        for (const Primitives::Primitive& primitive : framePrimitives) {
            const std::vector<Primitives::Vertex2D> projected =
                Primitives::BuildPrimitive2D(primitive, aspect);
            for (const Primitives::Vertex2D& v : projected) {
                if (vertices.size() >= kMaxVertices) break;
                vertices.push_back(DxVertex{v.x, v.y, 0.0f, v.r, v.g, v.b});
            }
        }

        for (const TextDraw& text : frameTexts) {
            const std::vector<Primitives::Vertex2D> textVertices = Primitives::BuildTextTriangles(
                text.text, text.x, text.y, text.scale, text.r, text.g, text.b);

            for (const Primitives::Vertex2D& v : textVertices) {
                if (vertices.size() >= kMaxVertices) break;
                const float nx = (v.x / widthF) * 2.0f - 1.0f;
                const float ny = 1.0f - (v.y / heightF) * 2.0f;
                vertices.push_back(DxVertex{nx, ny, 0.0f, v.r, v.g, v.b});
            }
        }

        D3D11_MAPPED_SUBRESOURCE mapped{};
        if (SUCCEEDED(impl->context->Map(impl->vertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped))) {
            memcpy(mapped.pData, vertices.data(), vertices.size() * sizeof(DxVertex));
            impl->context->Unmap(impl->vertexBuffer.Get(), 0);
        }

        impl->context->ClearRenderTargetView(impl->renderTarget.Get(), clearColor);

        D3D11_VIEWPORT viewport{};
        viewport.Width = static_cast<float>(impl->width);
        viewport.Height = static_cast<float>(impl->height);
        viewport.MinDepth = 0.0f;
        viewport.MaxDepth = 1.0f;
        impl->context->RSSetViewports(1, &viewport);

        ID3D11RenderTargetView* rtv = impl->renderTarget.Get();
        impl->context->OMSetRenderTargets(1, &rtv, nullptr);
        impl->context->IASetInputLayout(impl->inputLayout.Get());
        impl->context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

        UINT stride = sizeof(DxVertex);
        UINT offset = 0;
        ID3D11Buffer* vb = impl->vertexBuffer.Get();
        impl->context->IASetVertexBuffers(0, 1, &vb, &stride, &offset);
        impl->context->VSSetShader(impl->vertexShader.Get(), nullptr, 0);
        impl->context->PSSetShader(impl->pixelShader.Get(), nullptr, 0);
        impl->context->Draw(static_cast<UINT>(vertices.size()), 0);

        impl->swapChain->Present(1, 0);
#endif
        framePrimitives.clear();
        frameTexts.clear();
    }

    bool DirectXBackend::ReadPixels(int width, int height, unsigned char* outPixels) {
#ifdef _WIN32
        if (!initialized || !impl || !outPixels || width <= 0 || height <= 0) return false;

        // Leitura de pixels no DirectX 11 requer staging buffer + CopyResource;
        // implementação básica retorna false por enquanto.
        (void)width;
        (void)height;
        (void)outPixels;
        return false;
#else
        (void)width;
        (void)height;
        (void)outPixels;
        return false;
#endif
    }

    void DirectXBackend::MakeCurrent() {
        // DirectX 11 não usa contexto global vinculado; sem o que fazer aqui.
    }

    const char* DirectXBackend::GetExtensionName(size_t index) {
        if (index >= supportedExtensions.size()) return nullptr;
        return supportedExtensions[index];
    }

    size_t DirectXBackend::GetExtensionCount() {
        return supportedExtensions.size();
    }
}
