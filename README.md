# TDarkEngine

Motor de jogo/editor em desenvolvimento. O núcleo (`TDarkEngine.Core`) é C++ e implementa matemática, cena, primitivos, temporizadores e backends de renderização. O `TDarkEngine.Engine` é a biblioteca C# de bindings P/Invoke, espelhos de matemática, componentes, cache TOON e wrappers de cena/prefab. O `TDarkEngine.Utilities` é um esqueleto e o `GameEditor` ainda não foi criado.

## Estado atual

**Implementado**
- Matemática nativa (`Vector2`, `Vector3`, `Quaternion`, `Matrix4x4`, `Transform`) com testes nativos; espelhos blittable em C# chamam o Core.
- Cena nativa com hierarquia, transforms locais/mundos, propagação de dirty, estado ativo e render set incremental.
- Sistema de componentes com `[Component]`, descritores TOON imutáveis e invalidação por eventos de script.
- Prefabs em memória com configuração fortemente tipada; só renderizam com `ScriptBehaviour` válido.
- Temporizadores nativos e `CoreTimer`; HUD `DrawText` com fonte bitmap.
- Primitivos (cube, circle, rectangle, sphere, triangle, pyramid, plane, cylinder, cone e line) e backends Vulkan/OpenGL/DirectX/SDL.
- Build via `Makefile`; testes nativos passam.

**Pendente**
- Asset Manager (SHA-256 e validação `.hash`).
- `GameEditor`/tooling de UI e manipulação de transform (Move/Rotate/Scale).
- Geração de cena inicial com `TerrainComponent`.
- Exibição dual de unidades no Editor.

## Estrutura do Projeto

```
src/
├── TDarkEngine.Core/            # Core C++ (matemática, cena, primitivos, tempo, render)
│   ├── include/                 # Headers públicos (Math, Scene, Primitives, Rendering, CoreApi.h)
│   ├── src/                     # Implementações (API C, backends, primitivos, cena, timers)
│   ├── examples/                # Exemplo de backend e testes nativos
│   ├── Makefile                 # Build do Core
│   └── CMakeLists.txt           # Build alternativo do Core
├── TDarkEngine.Engine/          # Bindings C#, matemática espelhada, componentes, TOON, cena/prefab
│   ├── src/
│   ├── examples/TDarkEngine.Engine.Example/
│   └── TDarkEngine.Engine.csproj
├── TDarkEngine.Utilities/       # Esqueleto de utilitários C# (sem código-fonte atual)
│   └── TDarkEngine.Utilities.csproj
docs/                            # ROADMAP e documentação
SPECS/                           # Especificações técnicas
```

O `GameEditor` (UI e ferramentas de design) está planejado, mas ainda não existe.

## Pré-requisitos

- `g++` com suporte a C++17
- SDL2 (`libsdl2-dev`)
- Vulkan (`libvulkan-dev`)
- OpenGL/EGL (`libgl1-mesa-dev`, `libegl1-mesa-dev`)
- X11 e Wayland (`libx11-dev`, `libwayland-dev`, `libwayland-egl-dev`)
- `.NET SDK` 10 para os projetos C#
- CMake apenas para builds independentes do Core; o build oficial é o `Makefile`

## Compilação

O `Makefile` da raiz é o método autorizado para compilar e linkar todos os projetos. O Engine constrói o Core antes e embute a biblioteca nativa na saída/publish.

```bash
# Compilar Utilities e Engine (o Engine também compila o Core)
make

# Compilar apenas o Core C++ (bibliotecas estática e compartilhada)
make core

# Compilar o projeto C# Utilities
make utilities

# Compilar o projeto C# Engine (constrói o Core antes)
make engine

# Compilar o exemplo C# que consome o Core via P/Invoke
make example

# Compilar e executar o exemplo (ex.: make run ARGS="SDL")
make run ARGS="SDL"

# Compilar e executar os testes nativos de matemática/cena/timers
make unit-test

# Limpar artefatos de build
make clean
```

Exemplos de execução:

```bash
make run ARGS="--list-backends"
make run ARGS="SDL"
make run ARGS="--backend OpenGL"
```

## Backends de Renderização

Todos os backends implementam `IRenderBackend` e são selecionados via `BackendFactory`:

1. **Vulkan** – requer SDK do Vulkan
2. **OpenGL** – cross-platform (padrão em várias plataformas)
3. **DirectX** – somente Windows (requer SDK da Microsoft)
4. **SDL** – backend SDL2

A seleção automática é Vulkan > SDL > OpenGL > DirectX. O DirectX fica indisponível fora do Windows. Note que SDL2 é a decisão de interface do Editor; o backend SDL é uma implementação de renderização.

## Documentação

- [AGENTS.md](AGENTS.md) – Diretrizes de arquitetura
- [docs/ROADMAP.md](docs/ROADMAP.md) – Progresso do desenvolvimento
- [SPECS/000-PRIMITIVES.md](SPECS/000-PRIMITIVES.md) – Primitivos e `DrawPrimitive` unificado
- [SPECS/001-DLSS.md](SPECS/001-DLSS.md) – Upscaling (DLSS/FSR)
- [SPECS/002-MATH-SCENE-COMPONENTS.md](SPECS/002-MATH-SCENE-COMPONENTS.md) – Matemática, cena e componentes nativos
