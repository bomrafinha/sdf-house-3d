# Setup Guide — SDF House 3D

Detailed installation, build, and IDE setup instructions for **Linux** and **Windows**.

## Prerequisites

- **C++17 compiler:** `g++` (GCC 9+)
- **OpenGL 3.3+ compatible GPU/driver**
- **Libraries:** GLFW 3, GLEW, GLM
- **Build tool:** `make` (Linux) or `mingw32-make` (Windows MSYS2 / MinGW64)

---

## Linux (Ubuntu / Debian)

### 1. Install dependencies

```bash
sudo apt-get update
sudo apt-get install -y build-essential pkg-config libglfw3-dev libglew-dev libglm-dev
```

### 2. Build and run

```bash
make
./build/sdf-house-3d
```

For a debug build:

```bash
make debug
```

---

## Windows (MSYS2 / MinGW64 — Recommended)

### 1. Install MSYS2 and dependencies

Open the **MSYS2 MINGW64** shell and run:

```bash
pacman -S --needed mingw-w64-x86_64-gcc mingw-w64-x86_64-make mingw-w64-x86_64-glfw mingw-w64-x86_64-glew mingw-w64-x86_64-glm
```

### 2. Build and run

```cmd
mingw32-make
.\build\sdf-house-3d.exe
```

---

## VS Code & Antigravity

Open the repository folder directly in **VS Code** or **Google Antigravity**.

Preconfigured tasks (`.vscode/tasks.json`):

- **Build (Make - Release)** *(default build task)*
- **Build (Make - Debug)**
- **Run SDF House 3D**
- **Clean Build**

Preconfigured debug targets (`.vscode/launch.json`):

- **Debug SDF House 3D (Linux)**
- **Debug SDF House 3D (Windows MinGW)**

> Shaders and textures are copied next to the executable inside `build/`, and `resolveAssetPath()` locates them automatically regardless of the current working directory.
