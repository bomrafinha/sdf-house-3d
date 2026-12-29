<p align="center">
  <a href="README.md"><img src="https://img.shields.io/badge/English-EN-0052CC?style=plastic" alt="English" /></a>
  <a href="README.pt-BR.md"><img src="https://img.shields.io/badge/Portugu%C3%AAs-Brasil-009C3B?style=plastic" alt="Português (Brasil)" /></a>
  <img src="https://img.shields.io/badge/Idioma-Espa%C3%B1ol%20(Actual)-AA151B?style=plastic" alt="Español" />
</p>

<h1 align="center">SDF House 3D</h1>

<p align="center">
  <strong>Casa 3D interactiva renderizada en tiempo real con raymarching GLSL modular y Signed Distance Fields (SDF).</strong><br />
  Proyecto multiplataforma en C++17 / OpenGL 3.3 Core Profile con texturas procedurales, mapeo triplanar y dos modos de cámara.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Status-Completed-success?style=plastic" alt="Estado: Completado" />
  <img src="https://img.shields.io/badge/Academic-UCS-purple?style=plastic" alt="Académico: UCS" />
  <a href="https://github.com/bomrafinha/sdf-house-3d/commits/master">
    <img src="https://img.shields.io/github/last-commit/bomrafinha/sdf-house-3d?style=plastic&color=blue" alt="Último Commit" />
  </a>
  <a href="https://github.com/bomrafinha/sdf-house-3d/stargazers">
    <img src="https://img.shields.io/github/stars/bomrafinha/sdf-house-3d?style=plastic&color=yellow" alt="Stars" />
  </a>
  <a href="https://github.com/bomrafinha/sdf-house-3d/issues">
    <img src="https://img.shields.io/github/issues/bomrafinha/sdf-house-3d?style=plastic&color=orange" alt="Issues" />
  </a>
  <a href="./LICENSE">
    <img src="https://img.shields.io/github/license/bomrafinha/sdf-house-3d?style=plastic&color=lightgrey" alt="Licencia" />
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
  <a href="#-inicio-rápido">Inicio Rápido</a> ·
  <a href="#-demostración-y-capturas">Capturas</a> ·
  <a href="#-uso-y-ejemplos">Controles</a> ·
  <a href="#-documentación">Documentación</a> ·
  <a href="https://github.com/bomrafinha/sdf-house-3d/issues">Reportar Bug</a>
</p>

---

<p align="center">
  <img src="documentation/images/demo.gif" alt="Demostración en tiempo real de SDF House 3D" width="760" />
</p>

## 📌 Tabla de Contenidos

- [Acerca del Proyecto](#-acerca-del-proyecto)
- [Características Principales](#-características-principales)
- [Demostración y Capturas](#-demostración-y-capturas)
- [Arquitectura](#-arquitectura)
- [Inicio Rápido](#-inicio-rápido)
- [Uso y Ejemplos](#-uso-y-ejemplos)
- [Estructura del Proyecto](#-estructura-del-proyecto)
- [Documentación](#-documentación)
- [Soporte para Agentes de IA e IDEs](#-soporte-para-agentes-de-ia-e-ides)
- [Contexto Académico](#-contexto-académico)
- [Autoría y Créditos](#-autoría-y-créditos)
- [Licencia](#-licencia)

---

## 🎯 Acerca del Proyecto

**SDF House 3D** renderiza una casa amueblada en 3D (dormitorios, sala, cocina y baño) con puertas, ventanas y 10 objetos distintos mediante un enfoque creativo de **raymarching en el fragment shader**, en lugar de mallas poligonales tradicionales.

La CPU solo envía un quad de pantalla completa; cada pared, abertura, mueble, patrón procedural de ladrillos/porcelanato y textura triplanar se calcula matemáticamente en la GPU mediante módulos GLSL de Signed Distance Fields (SDF).

---

## ✨ Características Principales

- **Raymarching SDF Modular:** Cargador dinámico concatena 14 módulos GLSL al iniciar en un único fragment shader `#version 330 core`.
- **10 Objetos Amueblados:** Refrigerador, estufa (4 hornallas), fregadero, alacena, mueble de baño, cama, armario, cilindro de gas, taburete y caja.
- **Materiales Procedurales y Triplanares:** Paredes de ladrillo, suelo de porcelanato, normales con *bump mapping* y texturas sin distorsión UV.
- **Dos Modos de Cámara:** Navegación fluida en modo **Órbita** (predeterminado) y **Libre** mediante ratón, teclado y rueda.
- **Compilación Multiplataforma:** Funciona en **Linux** y **Windows** con `Makefile`, `CMakeLists.txt`, VS Code y Google Antigravity.

---

## 🎬 Demostración y Capturas

| Vista Superior | Vista Frontal Isométrica | Vista Trasera Isométrica |
| :---: | :---: | :---: |
| <img src="documentation/images/overview-top.png" alt="Vista superior" width="260" /> | <img src="documentation/images/overview-front.png" alt="Vista frontal" width="260" /> | <img src="documentation/images/overview-back.png" alt="Vista trasera" width="260" /> |

---

## 🧠 Arquitectura

```mermaid
flowchart LR
    CPU["CPU (src/main.cpp)<br/>Ventana, Cámara, Texturas"] -->|"Quad Fullscreen + Uniforms"| VS["Vertex Shader<br/>shaders/vertex.glsl"]
    VS --> FS["Fragment Shader Concatenado<br/>ShaderProgram"]
    Modules["Módulos GLSL<br/>common + casa + 10 objetos + texturas"] --> FS
    FS --> RM["Bucle de Raymarching<br/>(máx. 300 pasos)"]
    RM --> Shade["Normal + Bump +<br/>Shading Triplanar + Niebla + Gamma"]
```

Para detalles técnicos completos, consulta [documentation/es/architecture.md](documentation/es/architecture.md).

---

## 🚀 Inicio Rápido

### Prerrequisitos

- Compilador C++17 (`g++` o MSVC)
- Controladores OpenGL 3.3+, **GLFW 3**, **GLEW**, **GLM**
- `make` / `mingw32-make` o `cmake` (3.16+)

### Instalación y Ejecución

```bash
# 1. Clona el repositorio
git clone https://github.com/bomrafinha/sdf-house-3d.git
cd sdf-house-3d

# 2. Compila (Linux / Make)
make

# 3. Ejecuta
./build/sdf-house-3d
```

En **Windows (MSYS2 / MinGW64)** o con **CMake**:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/sdf-house-3d.exe   # o ./build/sdf-house-3d en Linux
```

> [!TIP]
> Para configuración detallada por sistema operativo (Ubuntu/Debian, Windows MSYS2, VS Code y Antigravity), consulta [documentation/es/setup_guide.md](documentation/es/setup_guide.md).

---

## 💡 Uso y Ejemplos

| Control | Acción |
| :--- | :--- |
| `W` / `A` / `S` / `D` | Mover cámara (modo Libre) o punto orbital (modo Órbita) |
| `Q` / `E` | Subir / bajar verticalmente |
| `Shift` | Moverse 4× más rápido |
| `Clic derecho + Arrastrar` o `Flechas` | Rotar la cámara |
| `Rueda del Ratón` | Acercar / alejar (zoom) |
| `O` | Alternar entre modo **Órbita** y **Libre** |
| `R` | Reiniciar cámara a la posición inicial |
| `Esc` | Salir de la aplicación |

---

## 📁 Estructura del Proyecto

```text
sdf-house-3d/
├── src/                         # Código fuente C++17 (main, ShaderProgram, Texture, stb_image)
├── shaders/                     # Shaders SDF modulares en GLSL 330 core
├── resources/textures/          # Texturas triplanares de los objetos
├── documentation/               # Guías, capturas y especificación original
│   ├── academic/                # PDF original de la especificación (UCS, portugués)
│   ├── en/                      # Guías técnicas en inglés
│   ├── pt-BR/                   # Guías técnicas en portugués
│   ├── es/                      # Guías técnicas en español
│   └── images/                  # Capturas de pantalla
├── .vscode/                     # Tareas, depuración, ajustes e IntelliSense de VS Code
├── .github/                     # Instrucciones Copilot, reglas, skills y CI workflow
├── .agents/                     # Reglas Antigravity y referencia compartida de skills
├── AGENTS.md                    # Instrucciones universales para agentes de IA
├── GEMINI.md                    # Puente corto para Antigravity
├── CMakeLists.txt               # Build multiplataforma con CMake
├── Makefile                     # Build Linux / MinGW Make
├── sdf-house-3d.code-workspace  # Workspace portátil VS Code / Antigravity
├── LICENSE                      # Licencia MIT
├── README.md                    # Documentación en inglés (principal)
├── README.pt-BR.md              # Documentación en portugués
└── README.es.md                 # Documentación en español
```

---

## 📚 Documentación

- [`documentation/es/setup_guide.md`](documentation/es/setup_guide.md) — Guía detallada de instalación y compilación (Linux, Windows, VS Code y Antigravity).
- [`documentation/es/architecture.md`](documentation/es/architecture.md) — Arquitectura de raymarching SDF modular y referencia de objetos.
- [`documentation/academic/sdf-house-3d-specification.pdf`](documentation/academic/sdf-house-3d-specification.pdf) — *(Especificación original — Portugués)*.
- [`documentation/ARQUIVOS_DE_APOIO_IA.md`](documentation/ARQUIVOS_DE_APOIO_IA.md) — Inventario de archivos de apoyo de IA *(Portugués)*.

---

## 🤖 Soporte para Agentes de IA e IDEs

- [`AGENTS.md`](AGENTS.md) — Instrucciones universales para agentes de IA.
- [`GEMINI.md`](GEMINI.md) — Puente corto para Antigravity.
- [`.github/copilot-instructions.md`](.github/copilot-instructions.md) — Contexto de GitHub Copilot y VS Code.
- [`.github/skills/build-and-verify/SKILL.md`](.github/skills/build-and-verify/SKILL.md) — Skill de compilación y verificación (compartida con Antigravity vía `.agents/skills.json`).

---

## 🎓 Contexto Académico

- **Institución:** Universidade de Caxias do Sul (UCS)
- **Asignatura:** Computação Gráfica (`FBI4007`) — 2025/4
- **Profesor:** Alexandre E. Krohn Nascimento
- **Autor:** Rafael Rossa (`@bomrafinha`)

---

## 👤 Autoría y Créditos

Desarrollado por **Rafael Rossa (`@bomrafinha`)**.

<p align="center">
  <a href="https://github.com/bomrafinha"><img src="https://img.shields.io/badge/GitHub-%23121011?style=plastic&logo=github&logoColor=white" alt="GitHub" /></a>
  <a href="https://www.linkedin.com/in/bomrafinha/"><img src="https://img.shields.io/badge/LinkedIn-%230077B5?style=plastic" alt="LinkedIn" /></a>
  <a href="https://www.youtube.com/bomrafinha"><img src="https://img.shields.io/badge/YouTube-%23FF0000?style=plastic&logo=youtube&logoColor=white" alt="YouTube" /></a>
  <a href="https://www.bomrafinha.dev"><img src="https://img.shields.io/badge/Blog-%23000000?style=plastic&logo=blogger&logoColor=white" alt="Blog" /></a>
</p>

---

## 📄 Licencia

Distribuido bajo la licencia MIT. Consulta [`LICENSE`](./LICENSE) para más detalles.
