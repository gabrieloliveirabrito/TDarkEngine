# SPEC: GameEditor 3D Runtime, Assets, Camera, Input and Lighting (P5)

**Status:** Planned
**Priority:** High

## Objective

Add the Core/Engine 3D foundation and editor integration needed for a real 3D viewport: camera, picking, input, mesh/texture/material/shader and shader caching, lighting, terrain/plane with a 1m checkerboard PNG, and 3D manipulation/gizmos. Integrate with the asset manager/optimization. Audio, physics, animation and hot reload are P6.

## Requirements

### Core/Engine 3D capabilities

- Camera with view/projection, orbit/pan/zoom, aspect/FOV handling and a picking strategy using primitive bounds/approximation (or a documented upgrade path).
- Input for keyboard, mouse and axis, with clear Editor-vs-runtime ownership; support viewport navigation and manipulation without duplicating simulation state.
- Mesh, texture, material and shader abstractions with GPU resource lifetime, import/asset integration and shader caching. Support the asset formats from P2 and optimized/LOD assets; no unrelated rendering features.
- Lighting: lights/shading integration with materials/meshes; keep existing primitive rendering behavior compatible or provide a clear migration path.
- Terrain/plane primitive with a generated checkerboard PNG: grayscale/white squares separated by 1m, stored as a separate hashed asset, sampled by the primitive. The asset manager/P2 owns generation/hash; this spec owns the primitive/rendering use.
- Core/Engine changes minimal and backward-compatible where possible; no duplicated math; Core remains authoritative; no child process.

### Editor integration and manipulation

- Scene tree/inspector integration for new 3D components/assets; select objects and manipulate transform/rotation/scale with gizmos in the Scene tab; camera orbit/pan/zoom; picking selects objects in the viewport.
- Property editors for new component types; errors/feedback; no reflection in the render loop; scene/tree updates through commands/undo/redo (P3/P6).
- Performance targets and profiling for viewport, shader cache, asset loading and manipulation; avoid per-frame allocation/reflection where practical.

### Asset/optimization integration

- Use P2 asset hashes/manifests, content cache, originals/optimized assets, LOD/decimation and texture compression/downsampling as applicable.
- Terrain checkerboard asset is generated/hash-validated separately; missing/invalid assets produce explicit errors/repair.
- Document supported import formats and limitations; no silent fallback to unoptimized assets without reporting.

## Constraints

- Core/Engine authoritative; in-process runtime, no child process; no JSON TDarkEngine data; no copied Engine source; hash validation mandatory.
- No audio/physics/animation/hot reload in this part; no unrelated renderer/backends changes.
- Preserve existing primitive/render behavior where required; update specs when decisions change requirements.

## Out of Scope

- Audio (Sound Listener/Source), physics, animation, hot reload `.cs`, full undo/redo expansion, packaging/WSL, advanced shader authoring.

## Implementation Strategy

1. Implement/extend Core/Engine camera, picking, input, mesh/texture/material/shader, shader cache and lighting; keep primitives compatible.
2. Add terrain/plane and the 1m checkerboard asset generation/hash integration.
3. Integrate asset manager/optimization and editor scene/inspector/gizmos; implement camera/orbit/picking/manipulation.
4. Profile and validate performance/acceptance; document limits.

## Acceptance Criteria

- 3D objects/meshes/textures/materials/shaders load/render; shader cache works; lights affect materials as specified.
- Camera orbit/pan/zoom and picking work; transform/rotation/scale gizmos manipulate selected objects and reflect in the scene/inspector.
- Terrain/plane uses the 1m grayscale/white checkerboard PNG asset; hash/validation works; missing assets error clearly.
- Asset optimization/LOD integrates where applicable; performance targets/metering documented.
- Existing primitive/render behavior remains compatible where required; no child process; no JSON TDarkEngine data; `make unit-test` does not regress.

## Agent Instructions

Inspect the project before modifying source code. Identify architectural limitations and propose solutions before implementation if necessary. Do not make unrelated changes. Update this SPEC when implementation decisions require changes to its requirements.
