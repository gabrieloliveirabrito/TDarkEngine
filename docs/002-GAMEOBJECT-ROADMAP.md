# 🗺️ ROADMAP: GameObject & Component System Development

## 🎯 Objective
Build the core object system and component registry with optimized caching.

## ✅ Current Status (Phase 1 - Foundation)
- **Completed:** Project architecture definition
- **Completed:** Core/Editor separation
- **Completed:** Build system with Makefile
- **Completed:** SDL2 backend decision

## ➡️ Next Phase: GameObject Base & Component System
**Goal:** Create the central `GameObject` class and TOON component registry.

### Tasks
1.  **GameObject Base Class:**
    - Base implementation with Transform reference
    - Event system for component updates
    - Reference counting and cleanup
2.  **Component Attribute `[Component]`:**
    - Define attribute for component registration
    - Auto-registration on assembly load
3.  **Component Registry (TOON Cache):**
    - Implement cache structure
    - Event-based invalidation mechanism
    - Script change event listeners

### Dependencies
- `src/TDarkEngine.Engine.csproj` - GameObject implementation and P/Invoke bindings to the C++ Core
- `src/TDarkEngine.Utilities.csproj` - Shared math types and cache utilities

## 🔗 Related Roadmaps
- See [001-MATH-ROADMAP.md](001-MATH-ROADMAP.md) for prerequisite Math System work
- See Phase 3 documentation for rendering backend integration
