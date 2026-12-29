# 🧠 AGENTS.md: Architecture Guidelines for AI Development Assistants

## 🎯 Objective
This document serves as a high-level context guide for any AI assistant (including this model) that needs to manipulate or understand the code of this project. It defines the architecture rules to ensure consistency.

**Related Documents:**
- [ROADMAP](docs/ROADMAP.md) - Development progress tracking
- [DLSS Spec](SPECS/001-DLSS.md) - Upscaling system specification
- [Math/Scene/Components Spec](SPECS/002-MATH-SCENE-COMPONENTS.md) - Native math, scene graph and cached prefab components
- [Primitives Spec](SPECS/000-PRIMITIVES.md) - Primitive separation and unified DrawPrimitive

**Do not create or modify roadmaps or other markdown files unless the user asks.**

## 🗓️ Planning vs. Build
- While acting as the Plan agent, requests to create or change docs, SPECs, scripts, code, or other artifacts are plans for later implementation, not permission to write them during planning.
- Do not create or modify those files until the user switches to Build mode and asks for the plan to be implemented.

## ⚙️ Project Guidelines
1.  **Code Location:** **All source code must be in the `src/` directory**. Never create application logic outside `src/` (except for `examples/` and `docs/`).
2.  **Project Structure:** Development must respect the distinct projects within `src/`:
    *   `src/TDarkEngine.Core`: C++ core for math, scene, primitives, timing, rendering and the C API.
        *   `include`: headers (`.h`).
        *   `src`: source files (`.cpp`).
        *   `examples`: backend example and native math/scene/timer tests.
        *   `external`: optional SDK folders (not committed).
        *   `Makefile` and `CMakeLists.txt`: Core build files; the root `Makefile` is the supported build entry point.
    *   `src/TDarkEngine.Engine/`: C# P/Invoke bindings to the C++ Core, managed math mirrors, components, TOON descriptors, scene/prefab wrappers, runtime/timers and the example app. It builds the Core first and bundles the native library in its output and publish/release.
    *   `src/TDarkEngine.GameEditor/`: UI and design tools (C#) — planned; not created yet.
    *   `src/TDarkEngine.Utilities/`: shared utilities (C#) — reserved scaffold; no source files yet.
3.  **Build System:** The root `Makefile` is the only authorized method to compile and link all projects. Never assume builds without the `Makefile`.
    *   Targets: `make` (utilities + engine), `make core`, `make utilities`, `make engine`, `make example`, `make run ARGS="..."`, `make unit-test` and `make clean`.
    *   **Core build dependency:** Whenever `TDarkEngine.Engine` is built, `TDarkEngine.Core` must also be built first (through its `Makefile`) so the native library required by P/Invoke exists. The Engine's csproj runs the Core Makefile, copies the native library to its output/publish, and the example consumes it through P/Invoke.
4.  **Interoperability:** The Editor must interact with the Core through explicit **Bindings**. Never assume the Editor can call native C++ functions without the correct binding.
5.  **Game Loop:** The game must *never* be a child process (`child process`). It must run in a lifecycle managed by `GameEditor`.

## 💡 Module Development Guidelines
- **GameObjects:** Every object must inherit from `GameObject`.
- **Components:** The component system must optimize the TOON cache to avoid reflection overhead at runtime. Cache invalidation must be triggered by script change events or assembly reload.
- **Rendering:** `IRenderBackend` must be the sole interface. Any backend change must be made through a context switch inside the Editor, without restart.
- **Math:** Runtime math must remain in the C++ Core. Managed `Vector2`/`Vector3`/`Quaternion` are blittable mirrors whose operators, rotations and Slerp call native exports; managed `Matrix4x4` is a data-only mirror. Do not duplicate math algorithms in C#.
- **Scenes and Prefabs:** The Core owns the scene graph, transforms, active state and render set. Managed components must forward changes immediately. A prefab renders only with a valid, enabled `ScriptBehaviour`; without one it stays in the scene but is not rendered.
- **Timing:** Timers live in the Core (`TimerManager`) and are exposed through disposable `CoreTimer` handles. Scripts create timers in `OnAttach` and dispose them in `OnDetach`.

## ⚠️ Code Security Rules
- **NEVER** modify directory structure or compilation logic without explicit mention of a `Makefile` update.
- **ALWAYS** assume the first task is to check dependencies and the correct path within `src/`.
- **ALWAYS** search online for the current state of external code if using SDKs, imports, references, packages.

## Architecture
- **ALWAYS** prioritize modularization and good coding practices, splitting into multiple files when necessary
- Use enumerators instead of scattered magic numbers.
- Prefer small names for classes and enumerators.

## 📋 Roadmap Integration
The following roadmap milestones inform implementation priorities and current status:

### Phase 1 - Math & GameObject Foundation — Completed
- **Math System:** Implemented in the C++ Core (`Vector2`, `Vector3`, `Quaternion`, `Matrix4x4`, `Transform`); C# mirrors are blittable and delegate operations/rotations/Slerp to native exports.
- **Native Scene:** Implemented in the Core with hierarchy, local/world transforms, dirty propagation, active state, destruction, cycle rejection and an incremental render set.
- **GameObject Base:** Implemented in the Engine with a mandatory `Transform`, components, hierarchy, activation and destruction.
- **Component Registry (TOON Cache):** Implemented with immutable descriptors, compiled getters/setters, generation and invalidation via script changes/assembly reload.
- **Runtime additions:** native timers with disposable handles, HUD `DrawText`, primitives and prefabs with the valid-script render rule.

### Phase 2 - Assets & Transform — In Progress (Transform and Prefabs completed; Asset Manager pending)
- **Asset Manager:** Pending; SHA-256 and `.hash` validation are not implemented.
- **Transform Component:** Completed as the mandatory managed `Transform` (position, rotation, scale) backed by the native transform.
- **Prefabs:** Completed in memory with strongly typed configuration; render only with a valid `ScriptBehaviour`.
- **Editor UX:** Pending; dual unit display requires the not-yet-created `GameEditor`.

### Phase 3 - Rendering & Interaction — In Progress (IRenderBackend completed; tooling and scene generation pending)
- **IRenderBackend:** Completed with Vulkan, OpenGL, DirectX and SDL implementations plus `BackendFactory` (Vulkan > SDL > OpenGL > DirectX; DirectX is Windows-only).
- **Editor Tooling:** Pending; Move/Rotate/Scale manipulation in the Editor GUI with SDL2 is not implemented.
- **Scene Generation:** Pending; no `TerrainComponent` or initial scene generation exists.

**Next Action:** Implement the Asset Manager (SHA-256 and `.hash` validation) and start the GameEditor/transform tooling.

## 🛠️ Graphics Backend Decision
- **Decision:** SDL2 as the default Editor interface backend; rendering is abstracted through `IRenderBackend` with Vulkan, OpenGL, DirectX and SDL implementations and a `BackendFactory` that selects Vulkan > SDL > OpenGL > DirectX (DirectX is Windows-only).
- **Justification:** Clean abstraction, multi-platform support, easy P/Invoke integration in C#.
- **Alternatives Considered:** GLFW (fewer features), raw OpenGL (unnecessary complexity).

**Special Feature: Upscaling Support (DLSS/FSR)**  
See [SPECS/001-DLSS.md](SPECS/001-DLSS.md) for the vendor-independent upscaling system that must be implemented. This includes NVIDIA DLSS and AMD FSR support within the SDL-based rendering architecture.

## 🔄 Implementation Principles
- Inspect the project before modifying source code
- Identify architectural limitations and propose solutions before implementation if necessary
- Do not make unrelated changes
- Keep the native Core authoritative for math and scene simulation; managed code should not duplicate algorithms or own simulation state
- Update this document and the affected SPECS when implementation decisions require changes to requirements
