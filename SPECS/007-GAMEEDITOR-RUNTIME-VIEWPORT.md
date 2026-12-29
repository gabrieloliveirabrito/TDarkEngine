# SPEC: GameEditor Runtime, Offscreen Viewport, Play/Stop and Scene Switching (P4)

**Status:** Planned
**Priority:** High

## Objective

Run the game in-process inside the Editor through an offscreen viewport, implement Play/Pause/Stop with edit-state restoration, backend switching without restarting the app, and basic scene switching. Expose/update `GameState`. Full 3D/audio/physics/animation/hot reload are later parts.

## Requirements

### Runtime host and lifecycle

- `GameRuntimeHost` in-process owns `CoreRuntime`/`SceneManager`/`Scene`, runs the game loop on a dedicated thread, manages delta time/FPS/events/errors and exposes state to the UI via marshaling.
- The Editor process owns the runtime/window/viewport; the game is never a child process. Backend/scene/runtime teardown/rebuild happens inside the Editor app, without restarting the application.
- Play starts execution; Pause freezes time/scripts while keeping the frame; Stop restores the edit snapshot, returns to the Scene tab and discards/changes made during play with a log. Editing is disabled/limited during play.
- Snapshot/restore must preserve the edit scene/selection/undo history as defined by P3; changes during play are discarded or explicitly handled; no silent loss.

### Offscreen viewport

- Integrate the P0-approved offscreen approach: Core renders to a texture/framebuffer; the Editor/Uno presents it. No native child window and no separate process.
- Handle input mouse/keyboard, resize/focus, viewport lifecycle, backend switch and errors; show clear loading/error states. If P0 selected the Avalonia fallback, use its offscreen/GL path instead; do not build both.
- The “Jogo” tab shows the runtime viewport; the “Cena” tab is edit mode. Play may switch to “Jogo”; Stop returns to “Cena”. Ensure ESC/core close behavior does not unexpectedly close the Editor; window close follows the editor lifecycle.

### Backend switching

- Top-bar backend control lists available backends and switches the runtime/scene recreation with the selected backend, preserving project/scene and undo history when possible, without restarting the app.
- If a backend is unavailable/fails, keep the previous runtime, show/log an error, and do not close the Editor. DirectX is Windows-only; Vulkan/OpenGL/SDL availability is platform/driver-dependent.
- FPS uses a rolling average; `GameState` exposes DeltaTime/FPS and other read-only runtime data, updated once per frame, thread-safe, no public setters.

### Scene switching

- Support loading/unloading scenes in the runtime and switching from the Editor; handle scene references/assets/state and basic transitions. Scene switching in the editor follows the same project/scene rules and dirty-state confirmation.
- Advanced transitions/fades and cross-scene persistent state are later unless implemented in this part; define behavior explicitly.

### Demo and scripts

- A demo project/scene runs with the runtime; scripts/timers update; `GameState` reflects play/pause/stop. Script loading/hot reload are P2/P6; this part uses the available loader/sample and clearly states limitations.
- Logging/errors from the runtime/core flow to the Editor console; no child process logs or silent failures.

## Constraints

- In-process only; no child process; Core authoritative; no JSON TDarkEngine data; no copied Engine source.
- Backend switch must not restart the app; Stop must restore edit state; undo/redo must remain coherent.
- Full 3D/audio/physics/animation/hot reload and advanced scene transitions are out of scope.

## Out of Scope

- Full 3D manipulation, audio, physics, animation, hot reload of `.cs`, advanced transitions/packaging/WSL.

## Implementation Strategy

1. Implement/integrate `GameRuntimeHost`, loop, FPS/GameState, play/pause/stop and snapshots.
2. Integrate the P0 offscreen viewport with input/resize/focus/lifecycle and fallback if selected.
3. Implement backend recreation/preservation and failure handling.
4. Implement basic scene loading/unloading/switching and dirty-state behavior.
5. Validate with the demo project, logs, undo/redo coherence and acceptance criteria.

## Acceptance Criteria

- Play/Pause/Stop work; Stop restores the edit snapshot and returns to the Scene tab; play-time changes are handled/discarded with logs.
- FPS/DeltaTime/other data are visible in `GameState` and the UI; reads are thread-safe/read-only.
- Backend switching recreates the runtime without restarting the app, preserves scene/history when possible, and fails gracefully with the previous backend retained.
- Scene switching works for basic scenes; assets/references/state behavior is explicit.
- Offscreen viewport shows the game with input/resize/focus; no native child window; single Editor process; no unintended ESC close.
- `make unit-test` does not regress; no JSON TDarkEngine data.

## Agent Instructions

Inspect the project before modifying source code. Identify architectural limitations and propose solutions before implementation if necessary. Do not make unrelated changes. Update this SPEC when implementation decisions require changes to its requirements.
