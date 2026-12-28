# SPEC: Primitive Separation & Unified DrawPrimitive

**Status:** Planned  
**Priority:** Medium

## Objective

Separate primitive definitions and builders into dedicated files within a separate folder in `TDarkEngine.Core`, and replace the multiple primitive-specific rendering methods on `IRenderBackend` with a single `DrawPrimitive` method that receives the primitive itself, optionally using an enumerator with parameters.

## Requirements

- Move primitive data, geometry builders and primitive-related helpers out of `Scene.h` and the rendering backends into dedicated files in a separate folder inside `src/TDarkEngine.Core/` (for example `include/Primitives/` and `src/Primitives/`).
- Keep primitive definitions independent from any specific rendering backend.
- Replace backend-specific methods such as `DrawCube` and `DrawText` on `IRenderBackend` with a unified `DrawPrimitive` method.
- `DrawPrimitive` must receive the primitive itself (its geometry/data and parameters).
- Provide the option to describe a primitive using an enumerator with the associated parameters passed to the method.
- Provide geometry builders/parameters for the supported primitives listed below.
- Keep existing rendering behavior (cube rendering and text overlay) working through the new `DrawPrimitive` API.
- Export the unified `DrawPrimitive` capability through the existing Core C API/bindings so the Engine/GameEditor can call it through the same primitive representation.

## Primitives

The primitives folder must provide, at minimum:

- **Cube** (cubo)
- **Circle** (círculo)
- **Rectangle** (retângulo)
- **Sphere** (esfera)
- **Triangle** (triângulo)
- **Pyramid** (pirâmide)
- **Plane / Quad** (plano)
- **Cylinder** (cilindro)
- **Cone** (cone)
- **Line** (linha)

Each primitive must have a corresponding enumerator value, parameter representation and geometry builder, and must be renderable through `DrawPrimitive`. Additional easy-to-render primitives may be included following the same pattern.

## Constraints

- The only expected functional change is the separation of primitives and the unified `DrawPrimitive` backend method; do not add unrelated rendering features.
- Do not tie primitive files to SDL, OpenGL, Vulkan, DirectX or any other backend.
- Keep `IRenderBackend` as the sole rendering interface.
- Preserve existing backend implementations and platform behavior.
- Keep the change compatible with the current P/Invoke bindings architecture.
- Avoid unnecessary dependencies and unrelated changes.

## Implementation Strategy

1. Inspect the current primitive definitions in `Scene.h`, `BitmapFont.h`, the rendering backends and `CoreApi`.
2. Create a dedicated primitives folder with separate files for primitive types, enumerators, parameters and geometry builders.
3. Define the primitive enumerator/parameter representation and the primitive data sent to the backend, covering the listed primitives (cube, circle, rectangle, sphere, triangle, pyramid, plane/quad, cylinder, cone and line).
4. Update `IRenderBackend` to expose `DrawPrimitive` instead of multiple primitive-specific methods.
5. Adapt all rendering backends (OpenGL, Vulkan, SDL and DirectX) to render primitives through `DrawPrimitive`.
6. Update the Core example and exported C API/Engine bindings to use the unified method.
7. Validate that the example still renders the cube and text overlay correctly.

## Acceptance Criteria

- Primitive definitions/builders live in separate files inside their own folder in `src/TDarkEngine.Core/`.
- `IRenderBackend` uses `DrawPrimitive` rather than several primitive-specific methods.
- `DrawPrimitive` accepts the primitive itself and supports the enumerator-with-parameters form.
- Each listed primitive (cube, circle, rectangle, sphere, triangle, pyramid, plane/quad, cylinder, cone and line) has a builder/parameter representation and can be rendered through `DrawPrimitive`.
- Existing rendering behavior (cube and text overlay) works through the new API.
- The unified method is callable through the exported Core API/bindings.
- No unrelated rendering features or behaviors are added.

## Agent Instructions

Inspect the project before modifying source code.

Identify architectural limitations and propose solutions before implementation if necessary.

Do not make unrelated changes. Update this SPEC when implementation decisions require changes to its requirements.
