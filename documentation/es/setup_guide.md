# Guía de Configuración — SDF House 3D

Instrucciones detalladas de instalación, compilación y uso en **Linux** y **Windows**.

## Prerrequisitos

- **Compilador C++17:** `g++` (GCC 9+) o MSVC (Visual Studio 2019+)
- **GPU/driver compatible con OpenGL 3.3+**
- **Bibliotecas:** GLFW 3, GLEW, GLM
- **Herramienta de build:** `make` / `mingw32-make` o `cmake` (3.16+)

---

## Linux (Ubuntu / Debian)

### 1. Instalar dependencias

```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake pkg-config libglfw3-dev libglew-dev libglm-dev
```

### 2. Compilar y ejecutar con Make

```bash
make
./build/sdf-house-3d
```

Para compilación de depuración:

```bash
make debug
```

### 3. Compilar y ejecutar con CMake

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/sdf-house-3d
```

---

## Windows (MSYS2 / MinGW64 — Recomendado)

### 1. Instalar MSYS2 y dependencias

Abre la terminal **MSYS2 MINGW64** y ejecuta:

```bash
pacman -S --needed mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-ninja mingw-w64-x86_64-glfw mingw-w64-x86_64-glew mingw-w64-x86_64-glm
```

### 2. Compilar y ejecutar con CMake

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/sdf-house-3d.exe
```

### 3. Compilar con MinGW Make

```cmd
mingw32-make
.\build\sdf-house-3d.exe
```

---

## VS Code y Antigravity

Abre [`sdf-house-3d.code-workspace`](../../sdf-house-3d.code-workspace) directamente en **VS Code** o **Google Antigravity**.

Tareas preconfiguradas (`.vscode/tasks.json`):

- **Build (Make - Release)** *(tarea predeterminada)*
- **Build (Make - Debug)**
- **Build (CMake Configure + Build)**
- **Run SDF House 3D**
- **Clean Build**

Configuraciones de depuración (`.vscode/launch.json`):

- **Debug SDF House 3D (Linux)**
- **Debug SDF House 3D (Windows MinGW)**

> Los shaders y texturas se copian junto al ejecutable en `build/`, y `resolveAssetPath()` los localiza automáticamente sin importar el directorio actual.
