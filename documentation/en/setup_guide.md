# Setup Guide — SDF House 3D

Detailed installation, build, and IDE setup instructions for **Linux** and **Windows**.

## Prerequisites

- **C++17 compiler:** `g++` (GCC 9+) or MSVC (Visual Studio 2019+)
- **OpenGL 3.3+ compatible GPU/driver**
- **Libraries:** GLFW 3, GLEW, GLM
- **Build tool:** `make` / `mingw32-make` or `cmake` (3.16+)

---

## Linux (Ubuntu / Debian)

### 1. Install dependencies

```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake pkg-config libglfw3-dev libglew-dev libglm-dev
```

### 2. Build and run with Make

```bash
make
./build/sdf-house-3d
```

For a debug build:

```bash
make debug
```

### 3. Build and run with CMake

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/sdf-house-3d
```

---

## Windows (MSYS2 / MinGW64 — Recommended)

### 1. Install MSYS2 and dependencies

Open the **MSYS2 MINGW64** shell and run:

```bash
pacman -S --needed mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-ninja mingw-w64-x86_64-glfw mingw-w64-x86_64-glew mingw-w64-x86_64-glm
```

### 2. Build and run with CMake

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/sdf-house-3d.exe
```

### 3. Build with MinGW Make

```cmd
mingw32-make
.\build\sdf-house-3d.exe
```

---

## VS Code & Antigravity

Open [`sdf-house-3d.code-workspace`](../../sdf-house-3d.code-workspace) directly in **VS Code** or **Google Antigravity**.

Preconfigured tasks (`.vscode/tasks.json`):

- **Build (Make - Release)** *(default build task)*
- **Build (Make - Debug)**
- **Build (CMake Configure + Build)**
- **Run SDF House 3D**
- **Clean Build**

Preconfigured debug targets (`.vscode/launch.json`):

- **Debug SDF House 3D (Linux)**
- **Debug SDF House 3D (Windows MinGW)**

> Shaders and textures are copied next to the executable inside `build/`, and `resolveAssetPath()` locates them automatically regardless of the current working directory.
