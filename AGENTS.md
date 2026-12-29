# AGENTS.md — SDF House 3D

Universal instructions for AI coding agents working in **SDF House 3D** (Antigravity, GitHub Copilot, and compatible tools).

> **Support files** ("arquivos de apoio"): governance, instructions, rules, skills, workflows, and IDE configs under `AGENTS.md`, `GEMINI.md`, `.github/`, `.agents/`, and `.vscode/`.

## Project Overview

- **What it is:** Cross-platform C++17 / OpenGL 3.3 Core Profile application that renders a 3D house with 10 furnished objects using **modular GLSL raymarching with Signed Distance Fields (SDF)** on a fullscreen quad.
- **Stack:** C++17, OpenGL 3.3 Core, GLFW 3, GLEW, GLM, `stb_image`, GLSL 330 core, Make / CMake.
- **Platforms:** Linux and Windows (MinGW / MSYS2 / MSVC).
- **Versioning policy:** `anosDoProjeto.mêsDoRelease.númeroDoRelease` (e.g., `1.12.1` / tag `v1.12.1`).
- **Commit convention:**
  - Issue fixes: `Fixed #<issueNumber> - yyyymmdd_hhmm`
  - General maintenance: `yyyymmdd_hhmm`

## Key Invariants (Do Not Break)

- **No absolute paths** in code, shaders, build scripts, docs, or IDE configs. Use relative paths and `resolveAssetPath()` in `src/main.cpp` for runtime assets.
- **GLSL module order matters:** `ShaderProgram` strips `#version` directives and BOM from every module, prepends `#version 330 core`, and concatenates `modulePaths` + `shaders/scene_main.glsl`. Every new SDF object module must be added to `modulePaths` in `src/main.cpp` and wired into `shaders/scene_main.glsl`.
- **OpenGL resource lifecycle:** destroy `g_textures`, shader programs, VBO/IBO/VAO, and `GLFWwindow` **before** calling `glfwTerminate()`.
- **Do not include `.cpp` files** from other `.cpp` files.
- **Never commit build artifacts or local metadata:** `build/`, `bin/`, `obj/`, `*.exe`, `*.zip`, `*.cbp`, `*.depend`, `*.layout`, `documentation/PENDENCIAS_DOCUMENTACAO.md`.

## Build & Verification Commands

- **Linux (Make):** `make` (Release), `make debug` (Debug), `make clean`
- **Windows (MinGW):** `mingw32-make` (Release), `mingw32-make debug` (Debug), `mingw32-make clean`
- **Cross-platform (CMake):** `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build`
- **Run:** `./build/sdf-house-3d` (Linux) or `.\build\sdf-house-3d.exe` (Windows)
- **GitHub Actions CI:** `.github/workflows/build.yml` builds on `ubuntu-latest` and `windows-latest`.

## Sources of Truth & Context Boundaries

- **Active code:** `src/`, `shaders/`, `resources/textures/`
- **Documentation:** `README.md` (EN), `README.pt-BR.md` (PT-BR), `README.es.md` (ES), `documentation/`
- **Original academic specification (read-only):** `documentation/academic/sdf-house-3d-specification.pdf` (Portuguese)
- **Encoding & language:** UTF-8 (no BOM), LF line endings, forward slashes `/` in all Markdown links. Primary docs/code comments in English; `README.pt-BR.md` in PT-BR; `README.es.md` in ES.

## Git Policy

- Read-only Git inspection (`git status`, `git diff`, `git log`) is allowed.
- Mutating Git commands (`commit`, `push`, `tag`, repo edits) require explicit user authorization.

## AI Support Map

| File | Purpose |
| :--- | :--- |
| `AGENTS.md` | Universal agent instructions (this file) |
| `GEMINI.md` | Short Antigravity bridge pointing to `AGENTS.md` |
| `.github/copilot-instructions.md` | VS Code / GitHub Copilot parity mirror |
| `.github/instructions/opengl-glsl.instructions.md` | Scoped C++/GLSL rules (`applyTo`) |
| `.agents/rules/opengl-glsl.md` | Antigravity mirror of scoped C++/GLSL rules |
| `.github/skills/build-and-verify/SKILL.md` | Build and smoke-check workflow |
| `.agents/skills.json` | Points Antigravity to `.github/skills` (no duplication) |
| `documentation/ARQUIVOS_DE_APOIO_IA.md` | Inventory report of support files |

## Completion Checklist

- Build succeeds cleanly without new warnings (`make` or `cmake --build build`).
- Shaders and textures are copied next to the executable in `build/`.
- Any documentation changes keep EN / PT-BR / ES in sync with valid relative links.
- No absolute paths, secrets, or generated binaries are staged for commit.
