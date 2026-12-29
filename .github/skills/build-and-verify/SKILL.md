---
name: build-and-verify
description: Compile SDF House 3D and verify shaders, textures, and documentation links on Linux or Windows.
argument-hint: "[release|debug|cmake]"
user-invocable: true
---

# Build and Verify — SDF House 3D

## When to Use

Use after editing C++ sources (`src/`), GLSL shaders (`shaders/`), build files (`Makefile`, `CMakeLists.txt`), or textures (`resources/textures/`).

## Procedure

1. **Build the project:**
   - Linux (`Make`): `make` (or `make debug` for Debug symbols).
   - Windows (`MinGW`): `mingw32-make` (or `mingw32-make debug`).
   - Cross-platform (`CMake`): `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build`.
2. **Verify assets next to binary:**
   - Confirm `build/shaders/scene_main.glsl` and `build/resources/textures/` exist.
3. **Verify shader module integrity:**
   - Confirm every shader listed in `modulePaths` inside `src/main.cpp` exists in `shaders/`.
4. **Optional runtime smoke test (requires display server):**
   - Launch `./build/sdf-house-3d` (Linux) or `.\build\sdf-house-3d.exe` (Windows) and verify stdout reports `OpenGL 3.3` with zero shader compile/link errors or texture load errors.
5. **Validate docs if edited:**
   - Ensure no local absolute filesystem links or OS drive paths exist in Markdown files.

## Expected Output

Report the exact build command run, exit status, compiler warnings (if any), and whether runtime smoke testing succeeded or was skipped due to a headless environment.
