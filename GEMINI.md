# GEMINI.md — SDF House 3D

Read [`./AGENTS.md`](./AGENTS.md) as the complete, authoritative source of instructions for this repository.

## Critical Summary

- **Architecture:** C++17 / OpenGL 3.3 Core Profile rendering a 3D house via modular GLSL SDF raymarching on a fullscreen quad.
- **Cross-platform:** Must build and run on both **Linux** and **Windows** using `Makefile` or `CMakeLists.txt` (`resolveAssetPath()` locates `shaders/` and `resources/`).
- **Shader pipeline:** `ShaderProgram` concatenates fragment modules from `shaders/` before `shaders/scene_main.glsl`; keep `modulePaths` in `src/main.cpp` in sync.
- **Resource safety:** Release textures, shader programs, buffers, and VAOs before `glfwTerminate()`.
- **Documentation & Git:** Keep `README.md`, `README.pt-BR.md`, and `README.es.md` synchronized with `style=plastic` badges and relative `/` links; never commit `build/` artifacts or `documentation/PENDENCIAS_DOCUMENTACAO.md`.
