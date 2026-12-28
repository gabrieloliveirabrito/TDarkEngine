# SPEC: GameEditor Platform Gate, Offscreen Viewport, TOON and Core Logging (P0)

**Status:** Planned
**Priority:** High

## Objective

Validate, before building the full editor, whether Uno Platform 7 can host the project and present an offscreen Core viewport. Define the priority order of missing Core features, a .NET TOON v4.4 codec and schema, and a Core-to-managed log bridge. The GameEditor sketch may proceed in parallel, but missing Core work remains the priority.

## Requirements

### Platform decision

- Primary: Avalonia 11 (`Avalonia.Desktop`, `net10.0`, Skia renderer), single-project C# desktop app under `src/TDarkEngine.GameEditor`. Windows/Linux/macOS desktop.
- The GameEditor is a graphical desktop application (Avalonia), not a terminal/console menu. The previous console `Program.cs` shell was replaced by `App`/`MainWindow` with navigation between splash, recent projects, project creation and the editor viewport.
- Validate `Avalonia.Desktop`, `net10.0`, Core/Engine builds, native library copy and desktop hosting on Linux (and Windows/macOS as available).

### Offscreen viewport

- Core renders offscreen to a texture/framebuffer; no OS window, native child window or separate process for the viewport.
- Present the texture in Uno, preferably through `SKCanvasElement`/`SKImage` or a GPU import path with zero-copy preference. CPU readback is a fallback only with a documented performance cap.
- Prototype acceptance: one frame in the viewport, target ~60 FPS, mouse/keyboard input, resize/focus, backend switch and lifecycle work. Measure CPU/GPU/readback and record limitations.
- The viewport is in-process and owned by the Editor runtime; the game is never a child process.

### Core gap inventory and priority

- Inventory all missing Core/runtime capabilities: offscreen rendering, camera/picking/input base, log bridge, mesh/texture/material/shader, shader caching, lighting, terrain/plane checkerboard, audio listener/source, physics, animation, script loading/hot reload, scene load/switch.
- Establish a priority order, starting with offscreen rendering, camera/picking/input base and the Core log bridge, then 3D assets/lighting, then audio/physics/animation/script hot reload. The Editor sketch can run in parallel but must not lower Core priority.
- Define minimal, backward-compatible Core/Engine APIs for the spike; do not rewrite the existing runtime/rendering.

### Camera, picking and input base

- Add a camera with view/projection, orbit/pan/zoom and a picking strategy using primitive bounds/approximation.
- Add input for keyboard, mouse and axis, enough to drive the offscreen viewport and editing; full 3D input/manipulation is P5.
- Keep input ownership clear between the Editor UI and the runtime; no duplicate simulation state.

### TOON codec and schema

- Adopt TOON v4.4 (Token-Oriented Object Notation) officially. Choose a .NET implementation with conformance tests, round-trip checks, licensing and performance review.
- Define a minimal TDarkEngine schema for a scene and project manifest: version, stable IDs, parent/active, transform, components/types, primitive parameters, script/assembly references and asset references with SHA-256.
- Binary assets remain native formats (PNG, models) referenced by the `.toon`; TDarkEngine data is not stored as JSON. Internal JSON, if any, is converted at the boundary.

### Core log bridge

- Expose Core logs through a C callback or minimal stderr capture; the Editor subscribes and forwards to the managed logger with a `Core` category.
- Make the bridge thread-safe, test backend initialization failures and avoid relying on visible `std::cerr`.

## Constraints

- Unofficial single-project Uno format; no parallel Avalonia implementation unless the gate fails.
- All source under `src/`; Core built before Engine/Editor through the authorized Makefiles.
- No child process for the game; Core remains authoritative for math/scene/rendering.
- No JSON for TDarkEngine project/scene data; `.toon` v4.4 is the storage format.
- No unrelated rendering, platform or packaging changes.

## Out of Scope

- Full three-screen editor UI, editing workflows, undo/redo, runtime play and asset optimization.
- Full 3D, audio, physics, animation and hot-reload implementations.
- Windows/macOS packaging, WSL integration and installer work.

## Implementation Strategy

1. Inventory the Core/Engine gaps and produce a prioritized backlog with owners and acceptance criteria.
2. Build the Uno desktop spike and the offscreen Core/texture prototype; measure and decide Uno vs Avalonia.
3. Implement the minimal camera/picking/input and Core log bridge prototypes.
4. Validate a .NET TOON v4.4 codec with conformance/round-trip tests and a minimal schema.
5. Record the platform decision, offscreen approach, Core priority order, codec and log contract in the spec/plan.

## Acceptance Criteria

- A written decision exists: Uno (preferred) or Avalonia fallback, with evidence.
- An offscreen frame is presented in the chosen UI with input/resize/focus/backend/lifecycle acceptable and no child process.
- The Core gap backlog is ordered; offscreen/camera/picking/input/log are addressed before full 3D/audio/physics.
- The TOON codec passes conformance/round-trip and a minimal scene/manifest schema.
- Core logs reach the managed logger/Editor path, including a backend initialization failure.
- `make unit-test` does not regress; existing builds remain compatible.

## Agent Instructions

Inspect the project before modifying source code. Identify architectural limitations and propose solutions before implementation if necessary. Do not make unrelated changes. Update this SPEC when implementation decisions require changes to its requirements.
