# ScatterTool — Unreal Engine 5 Editor Plugin

A custom editor mode plugin for Unreal Engine 5 that lets you paint and scatter actor instances across surfaces directly in the level viewport.

Built as a portfolio piece to demonstrate Unreal editor tooling: custom `FEdMode`, Slate UI, viewport interaction, and undo/redo integration.

---

## Features

- **Viewport brush** — live wireframe radius visualisation follows your cursor across world geometry via per-frame line trace
- **One-click scatter** — distributes N actor instances randomly within the brush radius using uniform random sampling
- **Surface-aware placement** — per-instance downward traces snap each actor to the underlying surface, with bounding box compensation to prevent sinking
- **Slope handling** — vertical offset is corrected for slope angle using the dot product of the hit normal and world up, keeping actors flush on angled surfaces
- **Align to normal** — optionally orients actors to the surface normal, with random yaw applied as a quaternion rotation around the normal axis
- **Random transform** — configurable scale range (uniform) and yaw range per scatter
- **Undo/redo** — every scatter operation is wrapped in `FScopedTransaction`, fully integrated with the editor undo stack
- **Slate panel** — clean toolkit panel with actor class picker (full class viewer), spinboxes for all parameters, and a checkbox for normal alignment

---

## Parameters

| Parameter | Description |
|---|---|
| Actor class | The actor type to scatter (any `AActor` subclass) |
| Radius | Brush radius in world units |
| Count | Number of instances per click |
| Scale min/max | Uniform scale range applied randomly per instance |
| Yaw min/max | Yaw rotation range in degrees |
| Align to normal | Orient Z axis to surface normal |

---

## Architecture

```
ScatterTool/
  Source/ScatterTool/
    Public/
      ScatterToolEditorMode.h       — FEdMode subclass, owns FScatterSettings
      ScatterToolEditorModeToolkit.h — FModeToolkit, hosts Slate panel
      ScatterSettings.h             — Plain struct, shared by pointer
    Private/
      ScatterToolEditorMode.cpp     — Viewport trace, render, scatter execution
      ScatterToolEditorModeToolkit.cpp — Slate widget construction
      ScatterToolModule.cpp         — Plugin module, mode registration
```

**Key design decisions:**

- `FEdMode` over `UEdMode` — legacy but stable API, better documented, matches the Foliage mode pattern
- `FScatterSettings` as a plain struct (no `UObject`) — kept simple, shared by raw pointer between the mode and toolkit
- Rejection sampling for uniform circle distribution — samples X/Y in `[-r, r]` and discards points outside the circle, giving true uniform density vs polar sampling which clusters toward the centre
- Bounding box placement — `GetActorBounds` after spawn, offset along world Z (or hit normal if align-to-normal) to sit flush on surface
- Quaternion yaw around normal — `FQuat(Hit.Normal, angle) * baseRotation` for correct rotation around an arbitrary axis on slopes

---

## Building

1. Clone or copy the `ScatterTool` folder into your project's `Plugins/` directory
2. Regenerate project files
3. Compile and launch the editor
4. Activate via the mode toolbar dropdown — **ScatterTool Mode**

Tested on Unreal Engine 5.7. Requires a C++ project.

---

## Usage

1. Activate **ScatterTool Mode** from the viewport toolbar
2. Select an actor class from the panel
3. Adjust radius, count, and transform ranges
4. Left-click anywhere in the viewport to scatter
5. Ctrl+Z to undo

---

## Possible extensions

- Erase mode (shift+click to remove actors within radius)
- Ghost preview before placement using instanced static mesh components
- Slope angle threshold filter
- Min spacing / Poisson-disc distribution
