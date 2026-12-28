# SPEC: Native Math, Scene Graph and Cached Component Prefabs

**Status:** Implemented  
**Priority:** High

## Objective

Move all runtime math to the C++ Core, manage GameObjects, Transforms, scenes and the set of renderable objects natively, and expose managed components/prefabs through reflection cached by TOON. The cached metadata must be ready for a future GameEditor inspector without introducing reflection in the render loop.

## Requirements

### C++ Math

- Provide `Vector2`, `Vector3`, `Quaternion`, `Matrix4x4` and `Transform` under `TDarkEngine::Math`.
- Support addition, subtraction, component-wise and scalar multiplication/division, length, normalization, dot/cross products, distances and approximate comparisons.
- Support quaternion composition, inverse, normalization, axis-angle and Euler rotations, vector rotation, matrix conversion and spherical interpolation.
- Use one documented convention everywhere: right-handed coordinates, column vectors and column-major matrix storage. `Transform` is `T * R * S`.
- The Engine must not duplicate math algorithms. Managed math types are blittable data mirrors whose operators, rotations, Slerp, normalization and vector operations call the native Core exports.
- Quaternion exposes Euler-degree creation on the type (`FromEulerDegrees`/`EulerDegrees`) and conversion back to Euler degrees as an instance method.

### Native Scene and Rendering

- The Core owns scenes, GameObjects, local/world transforms, hierarchy, active state and renderable primitive data through opaque handles.
- World matrices are cached and recomputed only for dirty objects and their descendants.
- The Core maintains a cached render set. An object belongs to it only when it is active in the hierarchy, has a primitive renderer and has a valid active script.
- Rendering a scene submits only that set to `IRenderBackend`; object matrices are already computed by the Core.
- A model matrix is applied once in the shared primitive geometry path, before backend projection.
- Text is not a primitive. HUD text uses a dedicated `DrawText` path with a complete ASCII bitmap font and pixel-space coordinates independent from 3D transforms.
- Object destruction removes descendants and updates the render set; hierarchy changes reject cycles.

### Managed Components, Prefabs and Reflection

- `GameObject` owns a native object handle and a mandatory managed `Transform`.
- Components inherit from `Component`; `[Component]` marks instance properties exposed by prefabs and the future editor.
- A prefab describes component types, property values and script references. It resolves those through reflection only when built or refreshed.
- Instantiating a prefab creates the native object and managed components. If it has no valid integrated `ScriptBehaviour`, it stays in the scene but is not rendered. Attaching/enabling a script makes it renderable; removing/disabling its last script removes it from rendering.
- Transforming or renderer changes are forwarded to the native scene immediately; unchanged objects require no per-frame managed work.
- Scripts receive `OnUpdate(float deltaTime)` from the active scene’s update loop. `CoreRuntime.Tick()` advances game time, time scale, pause and native timers once per frame.
- Timers live in the Core (`TimerManager`) and are controlled from the Engine through disposable `CoreTimer` handles. Scripts can create timers in `OnAttach` and dispose them in `OnDetach`.
- Prefab configuration is strongly typed (`AddComponent<T>(Action<T>)`) rather than string/object property tuples; `[Component]` metadata remains available to TOON and the future editor.

### TOON Cache

- TOON caches an immutable descriptor per component type: factory, `[Component]` properties, compiled getters/setters and display metadata.
- Cache keys include the component type and script generation. Entries are invalidated by script change events or assembly reload, releasing references to unloaded types.
- No reflection or cache lookup occurs while rendering frames. The future editor reads the same catalog to list components and properties.
- Components with missing scripts must not be treated as renderable and must remain discoverable for repair.

## Constraints

- All source code stays under `src/`; native C++ stays in `TDarkEngine.Core`, bindings and managed scene/prefab code in `TDarkEngine.Engine`.
- The Editor and scripts interact with native scene data only through bindings.
- `IRenderBackend` remains the sole rendering interface.
- `TDarkEngine.Core` must still be built through its Makefile before the Engine.
- Unrelated rendering behavior, primitive shapes and the existing direct `DrawPrimitive` API remain compatible.

## Out of Scope

- GameEditor UI panels and transform manipulators.
- A prefab serialization file format.
- Script compilation, runtime execution, hot-reload infrastructure and asset hashing.
- Physics, animation and gameplay systems.

## Implementation Strategy

1. Add the C++ math headers and replace ad-hoc rotation helpers in primitive building.
2. Add the native scene graph, transform dirty propagation and incremental render-set management.
3. Extend primitive rendering with a model matrix in shared geometry generation.
4. Export math operations, scene, transform, script-state, timing/timer and transformed-render functions through the Core C API and P/Invoke bindings.
5. Add managed scene/component/prefab wrappers, `[Component]`, TOON metadata cache and script change invalidation.
6. Add a native HUD `DrawText` path, `OnUpdate(deltaTime)`, native timers and strongly typed prefab configuration.
7. Update the Engine example to render a rotating hierarchy, select a backend, use `DrawText`, create/destroy a timer with a script and show the prefab only after it receives a script.

## Acceptance Criteria

- Vector/quaternion/matrix operations and transform hierarchy composition are available in the Core and covered by build-time checks.
- Setting a parent transform moves its children; unchanged subtrees do not recompute world matrices.
- A prefab without a valid script exists in the scene but its native render count is zero; attaching a script makes it one; disabling/removing it returns to zero.
- Destroying an object removes children and rendered entries without dangling handles.
- Scene rendering uses cached native world matrices and does not marshal per-object matrices from C#.
- `[Component]` properties are listed through TOON descriptors; invalidating a script generation forces descriptor recreation.
- `make all` succeeds through the project Makefiles and the example runs without managed exceptions.
