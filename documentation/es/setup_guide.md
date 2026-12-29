# Guía de Configuración — SDF House 3D

Instrucciones detalladas de instalación, compilación y uso en **Linux** y **Windows**.

## Prerrequisitos

- **Compilador C++17:** `g++` (GCC 9+)
- **GPU/driver compatible con OpenGL 3.3+**
- **Bibliotecas:** GLFW 3, GLEW, GLM
- **Herramienta de build:** `make` (Linux) o `mingw32-make` (Windows MSYS2 / MinGW64)

---

## Linux (Ubuntu / Debian)

### 1. Instalar dependencias

```bash
sudo apt-get update
sudo apt-get install -y build-essential pkg-config libglfw3-dev libglew-dev libglm-dev
```

### 2. Compilar y ejecutar

```bash
make
./build/sdf-house-3d
```

Para compilación de depuración:

```bash
make debug
```

---

## Windows (MSYS2 / MinGW64 — Recomendado)

### 1. Instalar MSYS2 y dependencias

Abre la terminal **MSYS2 MINGW64** y ejecuta:

```bash
pacman -S --needed mingw-w64-x86_64-gcc mingw-w64-x86_64-make mingw-w64-x86_64-glfw mingw-w64-x86_64-glew mingw-w64-x86_64-glm
```

### 2. Compilar y ejecutar

```cmd
mingw32-make
.\build\sdf-house-3d.exe
```

---

## VS Code y Antigravity

Abre la carpeta del repositorio directamente en **VS Code** o **Google Antigravity**.

Tareas preconfiguradas (`.vscode/tasks.json`):

- **Build (Make - Release)** *(tarea predeterminada)*
- **Build (Make - Debug)**
- **Run SDF House 3D**
- **Clean Build**

Configuraciones de depuración (`.vscode/launch.json`):

- **Debug SDF House 3D (Linux)**
- **Debug SDF House 3D (Windows MinGW)**

> Los shaders y texturas se copian junto al ejecutable en `build/`, y `resolveAssetPath()` los localiza automáticamente sin importar el directorio actual.
