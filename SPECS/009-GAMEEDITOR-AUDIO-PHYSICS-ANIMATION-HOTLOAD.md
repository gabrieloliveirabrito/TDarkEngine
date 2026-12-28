# SPEC: GameEditor Audio, Physics, Animation, Hot-Reload and Polish (P6)

**Status:** Planned
**Priority:** High

## Objective

Complete the gameplay/runtime foundation: Sound Listener/Source, physics, animation, custom hot-reload for `.cs` scripts, full undo/redo integration and multi-platform build/polish. Packaging/WSL integration remain follow-on hardening unless explicitly requested.

## Requirements

### Audio

- Sound Listener and Sound Source components with 2D/3D behavior, positioning/listener semantics, volume/mute/pan as specified, and integration with the runtime/scene.
- Audio asset/import path through the asset manager/hash system; missing/failed audio produces logs/errors, not silent failure. Audio engine/library choice is defined in this spec; no unrelated audio features.

### Physics

- Define the physics engine/API and scope (rigidbodies, colliders, triggers, integration with transforms/scene). Provide deterministic/stable behavior where required and expose enough to the Editor/runtime.
- Physics objects/components integrate with the scene/asset pipeline; errors/unsatisfied constraints are logged/reported. No unrelated physics features.

### Animation

- Define the animation system scope (clips, sampling, events, transform and/or skeletal as agreed) and integrate with GameObjects/components/runtime. Support looping/weights/events as specified; document limitations.
- Animation integrates with scene/asset/hot-reload workflows; missing clips/errors are reported.

### Hot-reload `.cs`

- Custom hot-reload pipeline for game scripts: file watching, compile/build, collectible AssemblyLoadContext/loading, script/component replacement, scene/state preservation, fallback to the last known good version, and logs/errors. This is not the Uno app Hot Reload, which applies to the Editor UI.
- Define behavior for missing dependencies, compile errors, script type changes, scene references and play/edit mode; no silent stale scripts. Test changing `.cs` files while running/editing.

### Undo/Redo and runtime coherence

- Extend command/transaction undo/redo to all editing operations defined across P3–P6 (transform, properties, components, hierarchy, file operations where applicable, 3D/audio/physics/animation changes as applicable), with grouping and per-scene/edit-mode semantics.
- Ensure coherence with Play/Pause/Stop, backend switches, scene switching and hot reload: disabled/limited during play where appropriate, restore snapshots/history, no silent loss. Redo works; document unavoidable limitations.

### Builds, packaging and polish

- Build Windows/Linux/macOS through the supported toolchains/CI; validate the native library/copy, offscreen viewport, Core logs, assets/hot reload and UI.
- Performance/reliability passes: startup, large scenes/assets, file explorer, logs, undo/redo, hot reload errors, backend/scene switches, high-DPI/resize.
- Packaging/empacotamento and Windows/WSL project integration are follow-on hardening; if included, define distribution/native library/path rules and do not break `src/`/project naming rules.

## Constraints

- In-process runtime/no child process; Core authoritative; no JSON TDarkEngine data; no copied Engine source; Engine reference, not copy.
- All generated projects follow naming/location rules (no `TDarkEngine.` prefix for games, PascalCase content, `examples/`/no `src/`).
- Core gaps remain priority; hot reload/physics/animation/audio must not silently block Core viewport/3D work.
- No unrelated engines/frameworks without a documented decision; update this spec when decisions change requirements.

## Out of Scope

- Installer/packaging and WSL remote integration unless explicitly added; advanced shader authoring; unrelated engine features.

## Implementation Strategy

1. Define audio/physics/animation scopes and dependencies; implement the smallest coherent slices with runtime/scene integration.
2. Implement custom `.cs` hot reload with watcher/compile/ALC/swap/fallback and tests.
3. Extend undo/redo commands and runtime/coherence behavior; test play/stop/backend/scene/hot reload interactions.
4. Add multi-platform builds/polish/performance; document packaging/WSL follow-ups.

## Acceptance Criteria

- Sound Listener/Source work with the defined 2D/3D behavior and asset/hash integration; errors are visible.
- Physics/animation provide the defined scope, integrate with scene/runtime and report failures; no silent breakage.
- Hot reload applies/tries script changes, preserves state where possible, falls back on failure and logs; Uno Hot Reload is not mistaken for script hot reload.
- Undo/redo covers the defined operations and stays coherent with play/stop/backend/scene/hot reload; no silent loss.
- Multi-platform builds/polish pass documented checks; naming/location/Engine-reference rules hold; `make unit-test` does not regress.

## Agent Instructions

Inspect the project before modifying source code. Identify architectural limitations and propose solutions before implementation if necessary. Do not make unrelated changes. Update this SPEC when implementation decisions require changes to its requirements.
