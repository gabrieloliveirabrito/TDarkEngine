# TDarkEngine

Motor de jogo/editor em desenvolvimento. O núcleo (`TDarkEngine.Core`) é escrito em C++; os demais projetos em `src/` são C# (.NET).

## Estrutura do Projeto

```
src/
├── TDarkEngine.Core/            # Core C++ (render, física e baixo nível)
│   ├── include/Rendering/       # Headers públicos (IRenderBackend, backends, Scene...)
│   ├── src/Rendering/           # Implementações dos backends
│   │   ├── Vulkanbackend.cpp
│   │   ├── SDLBackend.cpp
│   │   ├── OpenGLBackend.cpp
│   │   ├── DirectXBackend.cpp
│   │   └── BackendFactory.cpp
│   ├── examples/main.cpp        # Exemplo de seleção de backend
│   ├── external/                # SDKs externos (ignorado no Git)
│   ├── Makefile                 # Build do Core
│   └── CMakeLists.txt
├── TDarkEngine.GameEditor/      # Editor e ferramentas (C#, em desenvolvimento)
└── TDarkEngine.Utilities/       # Utilitários compartilhados (C#, em desenvolvimento)
docs/                            # Roadmaps e documentação
SPECS/                           # Especificações técnicas
```

## Pré-requisitos

- `g++` com suporte a C++17
- SDL2 (`libsdl2-dev`)
- Vulkan (`libvulkan-dev`)
- OpenGL (`libgl1-mesa-dev`)
- `.NET SDK` para os projetos C# (quando disponíveis)

## Compilação

O `Makefile` é o único método autorizado para compilar e linkar todos os projetos.

```bash
# Compilar o Core (e, futuramente, os projetos C#)
make

# Limpar artefatos de build
make clean

# Compilar e executar o exemplo do Core
make -C src/TDarkEngine.Core example
```

## Backends de Renderização

Todos os backends implementam `IRenderBackend`, selecionado via `BackendFactory`:

1. **Vulkan** – requer SDK do Vulkan
2. **OpenGL** – padrão para Linux/macOS
3. **DirectX** – Windows (requer SDK da Microsoft)
4. **SDL** – backend SDL2

## Documentação

- [AGENTS.md](AGENTS.md) – Diretrizes de arquitetura
- [docs/ROADMAP.md](docs/ROADMAP.md) – Progresso do desenvolvimento
- [SPECS/000-DLSS.md](SPECS/000-DLSS.md) – Especificação de upscaling (DLSS/FSR)
