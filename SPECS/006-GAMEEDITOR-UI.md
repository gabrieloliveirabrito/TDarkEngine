# SPEC: GameEditor UI, Editing, Undo/Redo and GameState (P3)

**Status:** Planned
**Priority:** High

## Objective

Deliver the three-screen editor shell and the core editing workflow: splash, recent projects, and the main editor with scene tree, viewport edit, inspector, Source file grid and log console. Add basic undo/redo and a global read-only `GameState`. Runtime play/offscreen integration and full 3D are later parts.

## Requirements

### Screens and layout

- Splash screen with startup stages and transition to recent projects; recent-projects screen with open/create and empty/error states; main editor window when a project is open.
- Main layout: top bar with Play/Pause/Stop, FPS, current backend and a button/menu to change it; left scene tree; center with “Cena” (edit) and “Jogo” (runtime) tabs; right inspector; bottom with “Arquivos” (Source grid) and “Console” (logs).
- Responsive/draggable panels, readable at 1280x720 and larger, high-DPI, clear button states, project/scene title, and a way back to recent projects. No overlapping panels; avoid blocking UI during runtime operations.
- The editor references the Engine/project; no copied Engine code; no child process for the game.

### Scene tree

- Show the current scene hierarchy with selection, rename, create primitive, delete (with confirmation), and add/remove/enable/disable `PrimitiveRenderer`/known components. Scene/tree updates come from editor commands, not per-frame reflection/polling.
- Display useful icons/state; support keyboard/mouse interaction; surface errors clearly.

### Inspector

- Show selected object name (rename), Transform (position, rotation in degrees, scale), then components with expand/collapse, enabled state, add/remove and property editors for supported types (float, int, bool, string, enum, vectors, quaternion, primitive parameters/type).
- Edits apply to the native/scene model immediately or through a defined command/transaction; invalid input shows feedback; no reflection in the render loop.
- If no object is selected, show a clear empty state; during runtime play, editing is disabled/limited per P4.

### Source file explorer

- Grid view of only the project `Source/` folder (not repository `src/`), with folders/files, icons, path/breadcrumb, refresh, double-click to open/select a scene/script, and context actions (new folder/file, rename, delete with confirmation) contained within `Source`.
- Virtualization/large-folder behavior; clear errors and never browse outside `Source`.

### Log console

- Console of logs with levels (Error/Warning/Info/Debug/Trace), level filter, search, clear, copy and auto-scroll; color/style differentiation; timestamps/category; includes Core logs via the P0/P1 bridge and managed game/editor logs.
- Not a shell/command terminal; no per-frame log spam; log file sink configured per session/project as appropriate.

### Undo/Redo (basic)

- Command/transaction-based undo/redo for transform, properties, add/remove component, hierarchy/rename, and applicable file operations; group drags/operations; per-scene/edit-mode stacks.
- During play, undo/redo is disabled/limited; Stop restores the edit snapshot while keeping history coherent; backend switch preserves history when the scene is preserved. No silent loss; redo works; document limitations.

### GameState

- Global/static `GameState` class in the Engine, accessible to game scripts and the Editor, read-only for consumers.
- Minimum properties: `DeltaTime` (seconds), `FPS` (rolling), `ElapsedTime`, `FrameCount`, `IsPlaying`, `Backend`, `SceneName`; extensible.
- Updated once per frame by the runtime host with thread-safe reads (snapshot/immutable/Volatile); no public setters; no mutable shared state; it does not replace the scene/simulation.

### Viewport edit shell

- Viewport edit area with primitives and a fixed/initial camera (offscreen integration per P0/P4; full camera/3D manipulation is P5). Scene tree/inspector edits reflect in the viewport; no full 3D/gizmo implementation in this part.
- Show loading/error states if the runtime/offscreen viewport is unavailable.

## Constraints

- Uno 7 desktop/Skia; no child process; Core authoritative; no JSON for TDarkEngine data; no copied Engine source.
- Undo/Redo must not lose edits silently; GameState must remain read-only for consumers.
- No full 3D, physics/animation/audio, runtime play integration or hot reload in this part.

## Out of Scope

- Full 3D camera/gizmos/mesh/material/shader/lighting/terrain, runtime play/pause/stop/offscreen integration, hot reload, audio/physics/animation, packaging/WSL.

## Implementation Strategy

1. Build the three screens and main layout with placeholder/runtime hooks.
2. Implement scene tree/inspector/property editing and Source grid.
3. Implement log console and Core/managed log integration.
4. Implement command/undo/redo and `GameState` exposure/read-only behavior.
5. Wire the edit viewport shell and validate acceptance criteria.

## Acceptance Criteria

- Three screens navigate without recreating the app; layout is usable at target sizes.
- Scene tree/inspector edits apply; undo/redo works for basic edits; play/stop/backend behavior is defined.
- Explorer lists only `Source` and supports the defined navigation/actions; logs/Core logs appear with filters.
- `GameState` is accessible, read-only for consumers, and updated with DeltaTime/FPS/other data; no public setters.
- No child process; no JSON TDarkEngine data; `make unit-test` does not regress.

## Agent Instructions

Inspect the project before modifying source code. Identify architectural limitations and propose solutions before implementation if necessary. Do not make unrelated changes. Update this SPEC when implementation decisions require changes to its requirements.
