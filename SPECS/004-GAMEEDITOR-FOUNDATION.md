# SPEC: GameEditor Foundation, Core Minimum, Uno Build and Shell (P1)

**Status:** Planned
**Priority:** High

## Objective

Deliver the foundational build and shell: the minimal Core work needed for offscreen rendering and editing, an Uno 7 desktop application, project data model/naming rules, managed logging with Core bridge, and TOON schema/codec integration. Full editing, runtime play and asset management are later parts.

## Requirements

### Core minimum

- Implement the P0-approved minimal Core/Engine work: offscreen render target/texture with lifecycle, camera/picking/input base, and Core log callback/capture.
- Keep existing APIs/behavior backward-compatible; add exports/bindings and tests. Core remains authoritative; no duplicated math/scene simulation.
- Ensure the native library is built and copied correctly for the Uno app output/publish.

### Avalonia application and build

- Create the Avalonia 11 desktop application (`Avalonia.Desktop`, `net10.0`, Fluent dark theme), a project reference to `TDarkEngine.Engine` (no copied Engine source), and the native build/copy wiring.
- Add root Makefile targets `editor`, `run-editor` and clean behavior; preserve existing targets and `make unit-test`.
- Build/copy Core native library for the app output; validate Linux, then Windows/macOS builds as available.

### Shell and navigation

- Splash screen with real startup stages (Core/Engine, backends, logging, project/recent data) and a transition to the recent-projects screen; no artificial long delay.
- Recent-projects screen and a shell (`MainWindow` + `AppViewModel`) that navigates to the editor; project open/create flows are implemented; the shell/navigation exists.
- Professional dark theme, window title/lifecycle, high-DPI/responsive basics; no gameplay logic yet.

### Logging

- Managed logger in `TDarkEngine.Engine` with levels, categories, timestamps, console/file/UI sinks and optional in-game overlay.
- Core log bridge from P0 feeds the managed logger; Editor console shows entries in real time; no per-frame logs.
- Console is a log console, not a shell; errors/warnings/info/debug/trace are distinguishable.

### TOON and project data model

- Integrate the chosen .NET TOON v4.4 codec with strict validation and round-trip tests.
- Define the minimal TDarkEngine project model and `.toon` schema: manifest outside `Source/`, `Source/` as explorer root, stable IDs, scene/component/asset references, SHA-256, backend, initial scene, scripts/assembly.
- Enforce naming/location rules in the model/validation: `TDarkEngine.` prefix only for `src/` projects; generated game projects have no such prefix; all created content/files/folders are PascalCase (build outputs/tool metadata excepted); generated projects live under `examples/` and never `src/`; the Engine is referenced, not copied.
- The project creator implementation is P2; P1 defines the model and validation rules.

## Constraints

- Avalonia single-project format; `net10.0`/Skia/Fluent dark theme; no WinAppSDK/WinUI head.
- Core built before Engine/Editor; no child process; Core authoritative.
- No JSON for TDarkEngine data; TOON v4.4 for manifest/scenes/metadata. Binary assets remain native with hash references.
- No full editor UI/editing/runtime/asset optimization beyond the shell, viewport and project flows in this part.

## Out of Scope

- Full three-screen editor workflows, scene/inspector editing, undo/redo, runtime play/pause/stop, offscreen presentation integration beyond the P0 prototype, asset manager, 3D/audio/physics/animation and hot reload.

## Implementation Strategy

1. Implement/verify the minimal Core offscreen/camera/picking/input/log work and bindings.
2. Scaffold the Avalonia app and wire Core/Engine/native build; add Makefile targets.
3. Implement the managed logger, Core bridge and GUI shell viewmodels (splash, recent projects, project creation, editor viewport).
4. Integrate TOON codec and define/validate the project manifest/schema and naming/location rules.
5. Build the splash/recent shell and validate navigation/builds/tests.

## Acceptance Criteria

- `make editor` builds; `make run-editor` launches; `make unit-test` does not regress.
- Splash transitions to recent projects; core/log/TOON integration works; Core logs appear.
- Offscreen/camera/picking/input minimal prototypes pass the P0 criteria or the spec is updated.
- Project model enforces no `TDarkEngine.` prefix for generated games, PascalCase content, `examples/`/no `src/`, and Engine reference without copying code.
- TOON round-trip/conformance passes; no TDarkEngine JSON storage.

## Agent Instructions

Inspect the project before modifying source code. Identify architectural limitations and propose solutions before implementation if necessary. Do not make unrelated changes. Update this SPEC when implementation decisions require changes to its requirements.
