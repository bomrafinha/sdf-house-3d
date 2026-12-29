# Guia de Configuração — SDF House 3D

Instruções detalhadas de instalação, compilação e uso no **Linux** e **Windows**.

## Pré-requisitos

- **Compilador C++17:** `g++` (GCC 9+) ou MSVC (Visual Studio 2019+)
- **GPU/driver compatível com OpenGL 3.3+**
- **Bibliotecas:** GLFW 3, GLEW, GLM
- **Ferramenta de build:** `make` / `mingw32-make` ou `cmake` (3.16+)

---

## Linux (Ubuntu / Debian)

### 1. Instalar dependências

```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake pkg-config libglfw3-dev libglew-dev libglm-dev
```

### 2. Compilar e executar com Make

```bash
make
./build/sdf-house-3d
```

Para build de debug:

```bash
make debug
```

### 3. Compilar e executar com CMake

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/sdf-house-3d
```

---

## Windows (MSYS2 / MinGW64 — Recomendado)

### 1. Instalar MSYS2 e dependências

Abra o terminal **MSYS2 MINGW64** e execute:

```bash
pacman -S --needed mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-ninja mingw-w64-x86_64-glfw mingw-w64-x86_64-glew mingw-w64-x86_64-glm
```

### 2. Compilar e executar com CMake

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/sdf-house-3d.exe
```

### 3. Compilar com MinGW Make

```cmd
mingw32-make
.\build\sdf-house-3d.exe
```

---

## VS Code e Antigravity

Abra [`sdf-house-3d.code-workspace`](../../sdf-house-3d.code-workspace) diretamente no **VS Code** ou no **Google Antigravity**.

Tarefas pré-configuradas (`.vscode/tasks.json`):

- **Build (Make - Release)** *(tarefa de build padrão)*
- **Build (Make - Debug)**
- **Build (CMake Configure + Build)**
- **Run SDF House 3D**
- **Clean Build**

Perfis de debug pré-configurados (`.vscode/launch.json`):

- **Debug SDF House 3D (Linux)**
- **Debug SDF House 3D (Windows MinGW)**

> Os shaders e texturas são copiados automaticamente ao lado do executável em `build/`, e a função `resolveAssetPath()` os localiza independentemente do diretório atual de execução.
