# SPEC: GameEditor Projects, TOON Scenes and Asset Manager (P2)

**Status:** Planned
**Priority:** High

## Objective

Implement project creation/open/recent workflows, scene serialization in `.toon`, and the asset manager with SHA-256 validation and high-poly optimization. Enforce naming/location rules and reference the Engine without copying code. Runtime play and full 3D are later parts.

## Requirements

### Project creation, opening and recent projects

- Headless and UI project creation using one shared `ProjectCreator`. Headless mode takes `--headless --create --name --output examples/... --template ...`, prints/logs, uses exit codes, and refuses existing targets unless explicit `--force`.
- Generated game projects do **not** use the `TDarkEngine.` prefix. That prefix is reserved for `src/` projects (`TDarkEngine.Core`, `.Engine`, `.Utilities`, `.GameEditor`). The game folder/assembly/root namespace uses the chosen PascalCase name without that prefix; root namespace equals project/folder name; subnamespaces are `Name.Scripts`, etc.
- All files/folders of content/source created in a new project start with an uppercase letter and follow .NET PascalCase conventions, including non-C# files: `Source/`, `Scenes/`, `Scripts/`, `Art/`, `Main.toon`, `TerrainGrid.png`, `MyGame.csproj`. Build outputs (`bin`, `obj`, generated DLL/EXE) and hidden tool metadata (`.gitignore`, `.editorconfig`, `global.json`) are exceptions. Invalid/non-uppercase content names are normalized or fail clearly.
- Generated projects live under `examples/<Name>/`; never under `src/`. Headless `--output` is under `examples/`; UI defaults there and rejects `src/`; external paths require explicit user override. `src/.../examples` contains Engine code samples, not generated game projects.
- Reference `TDarkEngine.Engine` as a package reference (`PackageReference`) for distribution; use `ProjectReference` only as an explicit local-development fallback before packaging. Never include/copy Engine source. Build Core/Engine before the game project.
- Manifest `.toon` outside `Source/`: schema version, name, backend, source folder, initial scene, assembly/scripts, asset metadata and naming/version rules. `Source/` is the only explorer root; never expose repository `src/`.
- Recent projects persist per OS with limit/deduplication/missing-project handling; open/create/validate, dirty-state confirmation, and clear errors for missing/corrupt projects. Opening a non-conforming project reports the naming/prefix/location problem rather than silently accepting it.

### `.toon` scene serialization

- Serialize/deserialize scenes with TOON v4.4 and a TDarkEngine schema: version, stable IDs, parent/active, transform (position/rotation/scale), components/types, `PrimitiveRenderer`/parameters, script/assembly references and asset references with hashes. Map stable scene IDs to native IDs on load; support missing scripts/components as repairable, not crash-worthy.
- Canonical encoding: UTF-8, LF, fixed indentation, default delimiter, strict size/indent/duplicate validation; conformance/round-trip tests.
- No TDarkEngine data in JSON. If a legacy `.json` project exists, use one explicit importer; otherwise reject/report.

### Asset manager

- Scan/import assets with SHA-256, size, type, original path and metadata; store hashes in `.toon`/`.hash`; validate on import/open/load/change. Mismatch/corruption produces an explicit error/repair, never silent substitution.
- Content-addressed cache; preserve originals and optimized assets separately; record original hash and optimized hash; report costs/stats. Do not discard originals.
- Import/optimization formats defined by a spike: glTF/GLB, OBJ and others as needed. High-poly optimization includes LOD/decimation and texture compression/downsampling when applicable; deterministic, integrated with the manifest, and reversible via originals.
- Terrain/plane checkerboard asset: generate a separate grayscale/white checkerboard PNG with 1m squares, hash it through the asset manager, and reference it from the scene/primitive. The primitive/rendering use is P5.
- The Explorer shows only `Source` in a grid; assets are browsed/referenced there, not from repository `src/`.

## Constraints

- No `TDarkEngine.` prefix for generated game projects; only `src/` projects keep it.
- PascalCase for all created content/source/files/folders; build/tool metadata exceptions.
- No copying Engine code; use project/package reference.
- No TDarkEngine JSON; `.toon` v4.4 and strict schema.
- Hash validation is mandatory; optimization must preserve originals and be deterministic/reportable.
- No unrelated asset formats, runtime play, 3D rendering or physics/animation in this part.

## Out of Scope

- Full 3D mesh/material/shader/lighting rendering and manipulation, runtime play/pause/stop, hot reload, audio/physics/animation, packaging/WSL.

## Implementation Strategy

1. Implement `ProjectCreator` (headless/UI) with naming/location/prefix/Engine-reference rules and `.toon` manifest.
2. Implement recent projects, open/create/validation and dirty-state flow.
3. Implement `.toon` scene schema/serializer/deserializer with stable IDs and missing-script repair; test round-trips.
4. Implement asset scan/import/hash/validate/cache/manifest and the optimization spike; add terrain checkerboard generation/hash.
5. Validate headless creation, opening/saving, hash mismatch, high-poly optimization and Explorer-only-`Source`.

## Acceptance Criteria

- Headless/UI creation succeeds under `examples/<Name>/` with no `TDarkEngine.` prefix, PascalCase content, Engine reference and no `src/` output.
- Scene `.toon` round-trips; missing scripts/components are recoverable; no JSON data.
- Asset SHA-256 is computed/stored/validated; mismatch is detected; originals and optimized assets are preserved; high-poly optimization runs and reports.
- Terrain checkerboard PNG is generated/referenced/hash-validated for P5.
- Explorer only lists `Source`; `make unit-test` does not regress.

## Agent Instructions

Inspect the project before modifying source code. Identify architectural limitations and propose solutions before implementation if necessary. Do not make unrelated changes. Update this SPEC when implementation decisions require changes to its requirements.
