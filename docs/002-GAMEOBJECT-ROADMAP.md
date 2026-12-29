# 🗺️ ROADMAP: GameObject & Component System Development

## 🎯 Objective
Build the core object system and component registry with optimized caching.

## ✅ Current Status
- **Completed:** Project architecture definition.
- **Completed:** Core/Editor separation.
- **Completed:** Build system with Makefile (root Makefile orchestrates; Engine builds Core first).
- **Completed:** SDL2 backend decision (rendering backends: Vulkan/OpenGL/DirectX/SDL via `IRenderBackend` and `BackendFactory`).
- **Completed:** `GameObject` base with mandatory `Transform`, components, hierarchy, activation and destruction.
- **Completed:** `[Component]` attribute, `ComponentDescriptor` and `ToonCache` with immutable descriptors, compiled getters/setters, generation and invalidation via `ScriptChangeEvents`/assembly reload; explicit type discovery available for the future editor.
- **Completed:** Components (`PrimitiveRenderer`, `ScriptBehaviour`, `MissingScript`); in-memory `Prefab` with strongly typed `AddComponent<T>(Action<T>)`; render-only-with-valid-`ScriptBehaviour` rule.
- **Completed:** Native scene/prefab integration through Core C API and P/Invoke bindings; `SceneManager`, `CoreRuntime`, `CoreTimer`, HUD `DrawText` and primitives.
- **Note:** Math is implemented in the Core/Engine, not in `TDarkEngine.Utilities`; that project remains a reserved scaffold without source files.

## ➡️ Next Phase
GameObject/component foundation is complete. Next tracked items: Asset Manager (SHA-256 / `.hash`), GameEditor/transform tooling, and `TerrainComponent`/scene generation per [ROADMAP.md](ROADMAP.md).

## 📁 Dependencies
- `src/TDarkEngine.Core` - Native scene graph, timers, primitives and C API.
- `src/TDarkEngine.Engine` - GameObject implementation, components, TOON cache and P/Invoke bindings.

## 🔗 Related Roadmaps
- See [ROADMAP.md](ROADMAP.md) for overall phase tracking.
- See [SPECS/002-MATH-SCENE-COMPONENTS.md](../SPECS/002-MATH-SCENE-COMPONENTS.md) for the math/scene/component specification.
