# 🗺️ ROADMAP: Math System Development

## 🎯 Objective
Create the mathematical foundation for the TDarkEngine, implementing core vector and quaternion classes in C#.

## ✅ Current Status (Phase 1 - Foundation)
- **Completed:** Project architecture definition (`src/TDarkEngine.Core` for C++ code, remaining projects in `src/` for C# code, `docs/` for documentation).
- **Completed:** Responsibility separation between Core (C++) and Editor (C#).
- **Completed:** `Makefile` establishment as the build orchestrator.
- **Completed:** SDL2 selected as default Editor interface backend (decision in SPECS).

## ➡️ Next Phase: Math System Implementation
**Goal:** Define and implement `Vector3` and `Quaternion` in C#.

### Tasks
1.  **Vector3 Implementation:**
    - Basic operations: Add, Subtract, Multiply, Divide
    - Dot product and cross product
    - Magnitude, normalization, direction
    - Equality checks and comparisons
2.  **Quaternion Implementation:**
    - Construction from Euler angles
    - Rotation composition
    - Conjugate, inverse, normalize
3.  **Testing:** Create unit tests for all mathematical operations

## 📁 Dependencies
- `src/TDarkEngine.Utilities.csproj` - Math utility types (Vector3, Quaternion) and helper extensions
