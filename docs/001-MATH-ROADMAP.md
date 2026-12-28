# 🗺️ ROADMAP: Math System Development

## 🎯 Objective
Track the Math System foundation work of TDarkEngine.

## ✅ Current Status
- **Completed:** Project architecture definition (`src/TDarkEngine.Core` for C++ code, remaining projects in `src/` for C# code, `docs/` for documentation).
- **Completed:** Responsibility separation between Core (C++) and Editor (C#).
- **Completed:** `Makefile` establishment as the build orchestrator.
- **Completed:** SDL2 selected as default Editor interface backend (decision in SPECS).
- **Completed:** Native math implemented in `src/TDarkEngine.Core`: `Vector2`, `Vector3`, `Quaternion`, `Matrix4x4` and `Transform`, with documented conventions (right-handed, column vectors, column-major matrices, `Transform = T * R * S`) and native unit tests.
- **Completed:** C# blittable mirrors in `src/TDarkEngine.Engine` (`Vector2`, `Vector3`, `Quaternion`) whose operators/rotations/Slerp call native Core exports; managed `Matrix4x4` is a data-only mirror.
- **Note:** Math is intentionally implemented in the Core/Engine, not in `TDarkEngine.Utilities`; that project remains a reserved scaffold without source files.

## ➡️ Next Phase
No Math System work remains. The next roadmap items are the Asset Manager (SHA-256 / `.hash` validation) and the GameEditor/transform tooling, tracked in [ROADMAP.md](ROADMAP.md).

## 📁 Dependencies
- `src/TDarkEngine.Core` - Native math implementation and unit tests.
- `src/TDarkEngine.Engine` - C# blittable math mirrors and P/Invoke bindings.

## 🔗 Related Roadmaps
- See [ROADMAP.md](ROADMAP.md) for overall phase tracking.
- See [SPECS/002-MATH-SCENE-COMPONENTS.md](../SPECS/002-MATH-SCENE-COMPONENTS.md) for the math/scene/component specification.
