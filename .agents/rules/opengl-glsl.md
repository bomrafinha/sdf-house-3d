---
name: opengl-glsl-rules
description: Rules for editing C++17 OpenGL code and modular GLSL SDF raymarching shaders in SDF House 3D.
applyTo: "**/*.{cpp,h,glsl}"
---

# OpenGL & GLSL Rules

Mirror of `.github/instructions/opengl-glsl.instructions.md` for Antigravity.

## Required

- Target **OpenGL 3.3 Core Profile** and **GLSL 330 core** (`ShaderProgram` injects `#version 330 core` at the top of the concatenated fragment shader).
- Load runtime assets (`shaders/`, `resources/textures/`) through `resolveAssetPath()` so the executable works regardless of current working directory on Linux and Windows.
- Rotate surface normals back to world space when applying lighting to rotated SDF objects (see `stove` in `shaders/scene_main.glsl`).
- Initialize every uniform declared in a shader module (especially texture unit samplers, `u_useTex_*`, and `u_scale_*`).
- Release OpenGL textures, programs, buffers, and VAOs **before** `glfwTerminate()`.
- Guard division by zero and degenerate vector normalizations (e.g., `forwardXZ` length check, window width/height `<= 0`).

## Forbidden

- Do not `#include` `.cpp` files directly.
- Do not hardcode absolute filesystem paths.
- Do not assume Windows-only or Linux-only headers without `#ifdef _WIN32` / `#ifdef __linux__` guards.
- Do not allocate `ShaderProgram` with raw `new` without ownership (`std::unique_ptr`).
- Do not update window titles inside high-frequency cursor callbacks.

## Validation

- Compile cleanly with `make` (Linux) or `mingw32-make` / `cmake --build build` (Windows).
- Verify all `modulePaths` entries in `src/main.cpp` exist under `shaders/`.
