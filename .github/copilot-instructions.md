# GitHub Copilot Instructions — SDF House 3D

Mirror of [`AGENTS.md`](../AGENTS.md) for VS Code / GitHub Copilot.

## Project Overview

- **What it is:** Cross-platform C++17 / OpenGL 3.3 Core Profile application rendering a 3D house with 10 objects via **modular GLSL raymarching with Signed Distance Fields (SDF)**.
- **Stack:** C++17, OpenGL 3.3 Core, GLFW 3, GLEW, GLM, `stb_image`, GLSL 330 core, Make / CMake.
- **Versioning policy:** `anosDoProjeto.mêsDoRelease.númeroDoRelease` (e.g., `1.12.1` / tag `v1.12.1`).
- **Commit convention:** `Fixed #<issueNumber> - yyyymmdd_hhmm` (issues) or `yyyymmdd_hhmm` (maintenance).

## Key Invariants

- Use only relative paths (forward slashes `/` in Markdown) and `resolveAssetPath()` in C++ for runtime assets.
- Keep `modulePaths` in `src/main.cpp` synchronized with `shaders/scene_main.glsl`.
- Destroy OpenGL resources (`g_textures`, `ShaderProgram`, VBO/IBO/VAO, window) before `glfwTerminate()`.
- Never `#include` a `.cpp` file from another `.cpp` file.
- Never commit build outputs (`build/`, `bin/`, `*.exe`, `*.zip`) or `documentation/PENDENCIAS_DOCUMENTACAO.md`.

## Build Commands

- **Linux:** `make` | `make debug` | `make clean`
- **Windows (MinGW):** `mingw32-make` | `mingw32-make debug` | `mingw32-make clean`
- **CMake (all platforms):** `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build`

## Boundaries

- `documentation/academic/sdf-house-3d-specification.pdf` is read-only original reference material.
- Mutating Git actions require explicit user approval.
- Keep `README.md` (EN), `README.pt-BR.md` (PT-BR), and `README.es.md` (ES) aligned.
