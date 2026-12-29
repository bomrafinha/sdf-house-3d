<p align="center">
  <img src="https://img.shields.io/badge/Language-English%20(Current)-0052CC?style=plastic" alt="English" />
  <a href="README.pt-BR.md"><img src="https://img.shields.io/badge/Portugu%C3%AAs-Brasil-009C3B?style=plastic" alt="Português (Brasil)" /></a>
  <a href="README.es.md"><img src="https://img.shields.io/badge/Espa%C3%B1ol-ES-AA151B?style=plastic" alt="Español" /></a>
</p>

<h1 align="center">SDF House 3D</h1>

<p align="center">
  <strong>Interactive 3D house rendered in real time with modular GLSL raymarching and Signed Distance Fields (SDF).</strong><br />
  A cross-platform C++17 / OpenGL 3.3 Core Profile project featuring procedural masonry, triplanar textures, and dual camera modes.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Status-Completed-success?style=plastic" alt="Status: Completed" />
  <img src="https://img.shields.io/badge/Academic-UCS-purple?style=plastic" alt="Academic: UCS" />
  <a href="https://github.com/bomrafinha/sdf-house-3d/commits/master">
    <img src="https://img.shields.io/github/last-commit/bomrafinha/sdf-house-3d?style=plastic&color=blue" alt="Last Commit" />
  </a>
  <a href="https://github.com/bomrafinha/sdf-house-3d/stargazers">
    <img src="https://img.shields.io/github/stars/bomrafinha/sdf-house-3d?style=plastic&color=yellow" alt="Stars" />
  </a>
  <a href="https://github.com/bomrafinha/sdf-house-3d/issues">
    <img src="https://img.shields.io/github/issues/bomrafinha/sdf-house-3d?style=plastic&color=orange" alt="Issues" />
  </a>
  <a href="./LICENSE">
    <img src="https://img.shields.io/github/license/bomrafinha/sdf-house-3d?style=plastic&color=lightgrey" alt="License" />
  </a>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C++-%2300599C?style=plastic&logo=cplusplus&logoColor=white" alt="C++" />
  <img src="https://img.shields.io/badge/OpenGL-3.3%20Core-5586A4?style=plastic&logo=opengl&logoColor=white" alt="OpenGL 3.3 Core" />
  <img src="https://img.shields.io/badge/GLSL-330%20core-5586A4?style=plastic" alt="GLSL 330 core" />
  <img src="https://img.shields.io/badge/CMake-064F8C?style=plastic&logo=cmake&logoColor=white" alt="CMake" />
  <img src="https://img.shields.io/badge/Windows-0078D6?style=plastic" alt="Windows" />
  <img src="https://img.shields.io/badge/Linux-FCC624?style=plastic&logo=linux&logoColor=black" alt="Linux" />
</p>

<p align="center">
  <a href="#-quick-start">Quick Start</a> ·
  <a href="#-demo--screenshots">Screenshots</a> ·
  <a href="#-usage--examples">Controls</a> ·
  <a href="#-documentation">Documentation</a> ·
  <a href="https://github.com/bomrafinha/sdf-house-3d/issues">Report Bug</a>
</p>

---

<p align="center">
  <img src="documentation/images/overview-front.png" alt="SDF House 3D overview" width="760" />
</p>

## 📌 Table of Contents

- [About](#-about)
- [Key Features](#-key-features)
- [Demo & Screenshots](#-demo--screenshots)
- [Architecture](#-architecture)
- [Quick Start](#-quick-start)
- [Usage & Examples](#-usage--examples)
- [Project Structure](#-project-structure)
- [Documentation](#-documentation)
- [AI Agent & IDE Support](#-ai-agent--ide-support)
- [Academic Context](#-academic-context)
- [Author & Credits](#-author--credits)
- [License](#-license)

---

## 🎯 About

**SDF House 3D** renders a furnished 3D house (bedrooms, living room, kitchen, and bathroom) with doors, windows, and 10 distinct objects using a creative **fragment-shader raymarching** approach rather than traditional polygon meshes.

The CPU only submits a fullscreen quad; every wall, opening, piece of furniture, procedural brick/porcelain pattern, and triplanar texture is computed mathematically on the GPU via modular GLSL Signed Distance Field (SDF) shaders.

---

## ✨ Key Features

- **Modular SDF Raymarching:** Dynamic shader loader concatenates 14 GLSL modules at startup into a single `#version 330 core` fragment shader.
- **10 Furnished Objects:** Fridge, 4-burner stove, sink, wall cabinet, bathroom vanity, bed, wardrobe, gas cylinder, stool, and box.
- **Procedural & Triplanar Materials:** Brick masonry walls, porcelain floor tiles, bump-mapped normals, and seam-free triplanar image textures.
- **Dual Camera Modes:** Smooth **Orbit** (default) and **Free-fly** navigation with mouse, keyboard, and scroll wheel.
- **Cross-Platform Build:** Works on **Linux** and **Windows** via `Makefile`, `CMakeLists.txt`, VS Code, and Google Antigravity.

---

## 🎬 Demo & Screenshots

| Top View | Front Isometric View | Back Isometric View |
| :---: | :---: | :---: |
| <img src="documentation/images/overview-top.png" alt="Top view" width="260" /> | <img src="documentation/images/overview-front.png" alt="Front view" width="260" /> | <img src="documentation/images/overview-back.png" alt="Back view" width="260" /> |

---

## 🧠 Architecture

```mermaid
flowchart LR
    CPU["CPU (src/main.cpp)<br/>Window, Camera, Textures"] -->|"Fullscreen Quad + Uniforms"| VS["Vertex Shader<br/>shaders/vertex.glsl"]
    VS --> FS["Concatenated Fragment Shader<br/>ShaderProgram"]
    Modules["GLSL Modules<br/>common + house + 10 objects + textures"] --> FS
    FS --> RM["Raymarching Loop<br/>(max 300 steps)"]
    RM --> Shade["Normal + Bump +<br/>Triplanar Shading + Fog + Gamma"]
```

For full technical details, see [documentation/en/architecture.md](documentation/en/architecture.md).

---

## 🚀 Quick Start

### Prerequisites

- C++17 compiler (`g++` or MSVC)
- OpenGL 3.3+ drivers, **GLFW 3**, **GLEW**, **GLM**
- `make` / `mingw32-make` or `cmake` (3.16+)

### Installation & Run

```bash
# 1. Clone the repository
git clone https://github.com/bomrafinha/sdf-house-3d.git
cd sdf-house-3d

# 2. Build (Linux / Make)
make

# 3. Run
./build/sdf-house-3d
```

On **Windows (MSYS2 / MinGW64)** or with **CMake**:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/sdf-house-3d.exe   # or ./build/sdf-house-3d on Linux
```

> [!TIP]
> For detailed platform-specific setup (Ubuntu/Debian, Windows MSYS2, VS Code, and Antigravity), see [documentation/en/setup_guide.md](documentation/en/setup_guide.md).

---

## 💡 Usage & Examples

| Control | Action |
| :--- | :--- |
| `W` / `A` / `S` / `D` | Move camera (Free mode) or orbit target (Orbit mode) |
| `Q` / `E` | Move vertically up / down |
| `Shift` | Move 4× faster |
| `Right-click + Drag` or `Arrow Keys` | Rotate camera view |
| `Mouse Wheel` | Zoom in / out |
| `O` | Toggle between **Orbit** and **Free** camera modes |
| `R` | Reset camera to initial position |
| `Esc` | Exit application |

---

## 📁 Project Structure

```text
sdf-house-3d/
├── src/                         # C++17 source code (main, ShaderProgram, Texture, stb_image)
├── shaders/                     # Modular GLSL 330 core SDF shaders
├── resources/textures/          # Triplanar texture images for furniture objects
├── documentation/               # Guides, screenshots, and original specification
│   ├── academic/                # Original UCS assignment PDF (Portuguese)
│   ├── en/                      # English technical guides
│   ├── pt-BR/                   # Portuguese technical guides
│   ├── es/                      # Spanish technical guides
│   └── images/                  # Screenshots
├── .vscode/                     # VS Code tasks, launch, settings, IntelliSense
├── .github/                     # Copilot instructions, scoped rules, skills, CI workflow
├── .agents/                     # Antigravity rules and shared skills pointer
├── AGENTS.md                    # Universal AI agent instructions
├── GEMINI.md                    # Antigravity bridge
├── CMakeLists.txt               # Cross-platform CMake build
├── Makefile                     # Linux / MinGW Make build
├── sdf-house-3d.code-workspace  # Portable VS Code / Antigravity workspace
├── LICENSE                      # MIT License
├── README.md                    # English documentation (primary)
├── README.pt-BR.md              # Portuguese documentation
└── README.es.md                 # Spanish documentation
```

---

## 📚 Documentation

- [`documentation/en/setup_guide.md`](documentation/en/setup_guide.md) — Detailed installation and build guide (Linux, Windows, VS Code, Antigravity).
- [`documentation/en/architecture.md`](documentation/en/architecture.md) — Modular SDF raymarching architecture and object reference.
- [`documentation/academic/sdf-house-3d-specification.pdf`](documentation/academic/sdf-house-3d-specification.pdf) — *(Original specification — Portuguese)*.
- [`documentation/ARQUIVOS_DE_APOIO_IA.md`](documentation/ARQUIVOS_DE_APOIO_IA.md) — AI support files inventory *(Portuguese)*.

---

## 🤖 AI Agent & IDE Support

- [`AGENTS.md`](AGENTS.md) — Universal instructions for AI coding agents.
- [`GEMINI.md`](GEMINI.md) — Short Antigravity bridge.
- [`.github/copilot-instructions.md`](.github/copilot-instructions.md) — GitHub Copilot & VS Code context.
- [`.github/skills/build-and-verify/SKILL.md`](.github/skills/build-and-verify/SKILL.md) — Build and verification skill (shared with Antigravity via `.agents/skills.json`).

---

## 🎓 Academic Context

- **Institution:** Universidade de Caxias do Sul (UCS)
- **Course:** Computer Graphics (`FBI4007`) — 2025/4
- **Professor:** Alexandre E. Krohn Nascimento
- **Author:** Rafael Rossa (`@bomrafinha`)

---

## 👤 Author & Credits

Developed by **Rafael Rossa (`@bomrafinha`)**.

<p align="center">
  <a href="https://github.com/bomrafinha"><img src="https://img.shields.io/badge/GitHub-%23121011?style=plastic&logo=github&logoColor=white" alt="GitHub" /></a>
  <a href="https://www.linkedin.com/in/bomrafinha/"><img src="https://img.shields.io/badge/LinkedIn-%230077B5?style=plastic" alt="LinkedIn" /></a>
  <a href="https://www.youtube.com/bomrafinha"><img src="https://img.shields.io/badge/YouTube-%23FF0000?style=plastic&logo=youtube&logoColor=white" alt="YouTube" /></a>
  <a href="https://www.bomrafinha.dev"><img src="https://img.shields.io/badge/Blog-%23000000?style=plastic&logo=blogger&logoColor=white" alt="Blog" /></a>
</p>

---

## 📄 License

Distributed under the MIT License. See [`LICENSE`](./LICENSE) for details.
