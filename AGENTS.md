# 🧠 AGENTS.md: Architecture Guidelines for AI Development Assistants

## 🎯 Objective
This document serves as a high-level context guide for any AI assistant (including this model) that needs to manipulate or understand the code of this project. It defines the architecture rules to ensure consistency.

**Related Documents:**
- [ROADMAP](docs/ROADMAP.md) - Development progress tracking
- [DLSS Spec](SPECS/001-DLSS.md) - Upscaling system specification
- [Math/Scene/Components Spec](SPECS/002-MATH-SCENE-COMPONENTS.md) - Native math, scene graph and cached prefab components
**Do not create or modify roadmaps or other markdown files unless the user asks.**

## 🗓️ Planning vs. Build
- While acting as the Plan agent, requests to create or change docs, SPECs, scripts, code, or other artifacts are plans for later implementation, not permission to write them during planning.
- Do not create or modify those files until the user switches to Build mode and asks for the plan to be implemented.

## ⚙️ Project Guidelines
1.  **Code Location:** **All source code must be in the `src/` directory**. Never create application logic outside `src/` (except for `examples/` and `docs/`).
2.  **Project Structure:** Development must respect the distinct projects within `src/`:
    *   `src/TDarkEngine.Core`: C++ core for rendering, physics and other low-level systems.
        *   `include`: headers (`.h`).
        *   `src`: source files (`.cpp`).
        *   `external`: SDK folders for the project (not committed).
        *   `Makefile` and CMake files kept optimized for the build.
    *   `src/TDarkEngine.Engine/`: C# P/Invoke bindings to the C++ Core; supplies the Engine layer and Core native library to GameEditor and its generated releases.
    *   `src/TDarkEngine.GameEditor/`: UI and design tools (C#).
    *   `src/TDarkEngine.Utilities/`: Shared utilities (C#).
3.  **Build System:** The `Makefile` is the only authorized method to compile and link all projects. Never assume builds without the `Makefile`.
    *   **Core build dependency:** Whenever `TDarkEngine.Engine` is built, `TDarkEngine.Core` must also be built first (through its `Makefile`) so the native library required by P/Invoke exists. Never build Engine assuming Core was already built; the Engine project must also bundle the Core native library in its output and publish/release.
4.  **Interoperability:** The Editor must interact with the Core through explicit **Bindings**. Never assume the Editor can call native C++ functions without the correct binding.
5.  **Game Loop:** The game must *never* be a child process (`child process`). It must run in a lifecycle managed by `GameEditor`.

## 💡 Module Development Guidelines
- **GameObjects:** Every object must inherit from `GameObject`.
- **Components:** The component system must optimize the TOON cache to avoid reflection overhead at runtime. Cache invalidation must be triggered by script change events.
- **Rendering:** `IRenderBackend` must be the sole interface. Any backend change must be made through a context switch inside the Editor, without restart.

## ⚠️ Code Security Rules
- **NEVER** modify directory structure or compilation logic without explicit mention of a `Makefile` update.
- **ALWAYS** assume the first task is to check dependencies and the correct path within `src/`.
- **ALWAYS** search online for the current state of external code if using SDKs, imports, references, packages.

## Architecture
- **ALWAYS** prioritize modularization and good coding practices, splitting into multiple files when necessary
- Use enumerators instead of scattered magic numbers.
- Prefer small names for classes and enumerators.

## 📋 Roadmap Integration
The following roadmap milestones inform implementation priorities:

### Phase 1 - Math & GameObject Foundation
- **Math System:** Implement `Vector2`, `Vector3`, `Quaternion`, matrices and transforms in the C++ Core; the Engine only mirrors blittable data
- **Native Scene:** Manage GameObjects, Transforms and renderable state in the Core with dirty world transforms and an incremental render set
- **GameObject Base:** Create base `GameObject` class and property-level `[Component]` attribute
- **Component Registry (TOON Cache):** Cache reflection metadata for prefabs and editor discovery, with event-based invalidation

### Phase 2 - Assets & Transform
- **Asset Manager:** Implement SHA-256 hashing and `.hash` file validation
- **Prefabs:** Instantiate managed components through cached TOON descriptors; a prefab only renders while it has a valid integrated script
- **Editor UX:** Add dual unit display in Editor

### Phase 3 - Rendering & Interaction
- **IRenderBackend:** Create interface and Vulkan/DX mock implementations
- **Editor Tooling:** Implement transform manipulation (Move/Rotate/Scale) logic in SDL2 GUI
- **Scene Generation:** Implement initial scene generation with `TerrainComponent`

**Next Action:** Begin Math System module development (first item of Phase 1).

## 🛠️ Graphics Backend Decision
- **Decision:** SDL2 as default Editor interface backend
- **Justification:** Clean abstraction, multi-platform support, easy P/Invoke integration in C#
- **Alternatives Considered:** GLFW (fewer features), raw OpenGL (unnecessary complexity)

**Special Feature: Upscaling Support (DLSS/FSR)**  
See [SPECS/000-DLSS.md](SPECS/000-DLSS.md) for the vendor-independent upscaling system that must be implemented. This includes NVIDIA DLSS and AMD FSR support within the SDL-based rendering architecture.

## 🔄 Implementation Principles
- Inspect the project before modifying source code
- Identify architectural limitations and propose solutions before implementation if necessary
- Do not make unrelated changes
- Update this document and the affected SPECS when implementation decisions require changes to requirements