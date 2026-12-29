<p align="center">
  <a href="README.md"><img src="https://img.shields.io/badge/English-EN-0052CC?style=plastic" alt="English" /></a>
  <img src="https://img.shields.io/badge/Idioma-Portugu%C3%AAs%20(Atual)-009C3B?style=plastic" alt="Português (Brasil)" />
  <a href="README.es.md"><img src="https://img.shields.io/badge/Espa%C3%B1ol-ES-AA151B?style=plastic" alt="Español" /></a>
</p>

<h1 align="center">SDF House 3D</h1>

<p align="center">
  <strong>Casa 3D interativa renderizada em tempo real com raymarching GLSL modular e Signed Distance Fields (SDF).</strong><br />
  Projeto multiplataforma em C++17 / OpenGL 3.3 Core Profile com texturas procedurais, mapeamento triplanar e dois modos de câmera.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Status-Completed-success?style=plastic" alt="Status: Concluído" />
  <img src="https://img.shields.io/badge/Academic-UCS-purple?style=plastic" alt="Acadêmico: UCS" />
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
    <img src="https://img.shields.io/github/license/bomrafinha/sdf-house-3d?style=plastic&color=lightgrey" alt="Licença" />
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
  <a href="#-início-rápido">Início Rápido</a> ·
  <a href="#-demonstração-e-capturas-de-tela">Capturas</a> ·
  <a href="#-uso-e-exemplos">Controles</a> ·
  <a href="#-documentação">Documentação</a> ·
  <a href="https://github.com/bomrafinha/sdf-house-3d/issues">Reportar Bug</a>
</p>

---

<p align="center">
  <img src="documentation/images/demo.gif" alt="Demonstração em tempo real do SDF House 3D" width="760" />
</p>

## 📌 Sumário

- [Sobre o Projeto](#-sobre-o-projeto)
- [Principais Funcionalidades](#-principais-funcionalidades)
- [Demonstração e Capturas de Tela](#-demonstração-e-capturas-de-tela)
- [Arquitetura](#-arquitetura)
- [Início Rápido](#-início-rápido)
- [Uso e Exemplos](#-uso-e-exemplos)
- [Estrutura do Projeto](#-estrutura-do-projeto)
- [Documentação](#-documentação)
- [Suporte a Agentes de IA e IDEs](#-suporte-a-agentes-de-ia-e-ides)
- [Contexto Acadêmico](#-contexto-acadêmico)
- [Autoria e Créditos](#-autoria-e-créditos)
- [Licença](#-licença)

---

## 🎯 Sobre o Projeto

O **SDF House 3D** renderiza uma casa mobiliada em 3D (quartos, sala, cozinha e banheiro) com portas, janelas e 10 objetos diferentes usando uma abordagem criativa de **raymarching no fragment shader**, em vez de malhas poligonais tradicionais.

A CPU envia apenas um quad em tela cheia; cada parede, abertura, móvel, padrão procedural de tijolos/porcelanato e textura triplanar é calculado matematicamente na GPU por meio de módulos GLSL de Signed Distance Fields (SDF).

---

## ✨ Principais Funcionalidades

- **Raymarching SDF Modular:** Carregador dinâmico concatena 14 módulos GLSL na inicialização em um único fragment shader `#version 330 core`.
- **10 Objetos Mobiliados:** Geladeira, fogão (4 bocas), pia, armário aéreo, balcão de banheiro, cama, guarda-roupa, botijão de gás, banquinho e caixa.
- **Materiais Procedurais e Triplanares:** Paredes em alvenaria de tijolos, piso em porcelanato, normais com *bump mapping* e texturas de imagem sem distorção de UV.
- **Dois Modos de Câmera:** Navegação fluida em modo **Órbita** (padrão) e **Livre** via mouse, teclado e scroll.
- **Build Multiplataforma:** Funciona no **Linux** e **Windows** com `Makefile`, `CMakeLists.txt`, VS Code e Google Antigravity.

---

## 🎬 Demonstração e Capturas de Tela

| Vista Superior | Vista Frontal Isométrica | Vista Traseira Isométrica |
| :---: | :---: | :---: |
| <img src="documentation/images/overview-top.png" alt="Vista superior" width="260" /> | <img src="documentation/images/overview-front.png" alt="Vista frontal" width="260" /> | <img src="documentation/images/overview-back.png" alt="Vista traseira" width="260" /> |

---

## 🧠 Arquitetura

```mermaid
flowchart LR
    CPU["CPU (src/main.cpp)<br/>Janela, Câmera, Texturas"] -->|"Quad Fullscreen + Uniforms"| VS["Vertex Shader<br/>shaders/vertex.glsl"]
    VS --> FS["Fragment Shader Concatenado<br/>ShaderProgram"]
    Modules["Módulos GLSL<br/>common + casa + 10 objetos + texturas"] --> FS
    FS --> RM["Loop de Raymarching<br/>(máx. 300 passos)"]
    RM --> Shade["Normal + Bump +<br/>Shading Triplanar + Neblina + Gamma"]
```

Para detalhes técnicos completos, consulte [documentation/pt-BR/architecture.md](documentation/pt-BR/architecture.md).

---

## 🚀 Início Rápido

### Pré-requisitos

- Compilador C++17 (`g++` ou MSVC)
- Drivers OpenGL 3.3+, **GLFW 3**, **GLEW**, **GLM**
- `make` / `mingw32-make` ou `cmake` (3.16+)

### Instalação e Execução

```bash
# 1. Clone o repositório
git clone https://github.com/bomrafinha/sdf-house-3d.git
cd sdf-house-3d

# 2. Compile (Linux / Make)
make

# 3. Execute
./build/sdf-house-3d
```

No **Windows (MSYS2 / MinGW64)** ou via **CMake**:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/sdf-house-3d.exe   # ou ./build/sdf-house-3d no Linux
```

> [!TIP]
> Para configuração detalhada por sistema operacional (Ubuntu/Debian, Windows MSYS2, VS Code e Antigravity), consulte [documentation/pt-BR/setup_guide.md](documentation/pt-BR/setup_guide.md).

---

## 💡 Uso e Exemplos

| Controle | Ação |
| :--- | :--- |
| `W` / `A` / `S` / `D` | Mover câmera (modo Livre) ou alvo orbital (modo Órbita) |
| `Q` / `E` | Subir / descer verticalmente |
| `Shift` | Mover 4× mais rápido |
| `Botão direito + Arrastar` ou `Setas` | Girar a visão da câmera |
| `Scroll do Mouse` | Aproximar / afastar (zoom) |
| `O` | Alternar entre modo **Órbita** e **Livre** |
| `R` | Resetar câmera para a posição inicial |
| `Esc` | Fechar aplicação |

---

## 📁 Estrutura do Projeto

```text
sdf-house-3d/
├── src/                         # Código-fonte C++17 (main, ShaderProgram, Texture, stb_image)
├── shaders/                     # Shaders SDF modulares em GLSL 330 core
├── resources/textures/          # Texturas triplanares dos objetos
├── documentation/               # Guias, capturas e especificação original
│   ├── academic/                # PDF original da definição da UCS
│   ├── en/                      # Guias técnicos em inglês
│   ├── pt-BR/                   # Guias técnicos em português
│   ├── es/                      # Guias técnicos em espanhol
│   └── images/                  # Capturas de tela
├── .vscode/                     # Tasks, launch, settings e IntelliSense do VS Code
├── .github/                     # Instruções Copilot, regras, skills e workflow de CI
├── .agents/                     # Regras Antigravity e referência compartilhada de skills
├── AGENTS.md                    # Instruções universais para agentes de IA
├── GEMINI.md                    # Ponte curta para o Antigravity
├── CMakeLists.txt               # Build multiplataforma com CMake
├── Makefile                     # Build Linux / MinGW Make
├── sdf-house-3d.code-workspace  # Workspace portátil VS Code / Antigravity
├── LICENSE                      # Licença MIT
├── README.md                    # Documentação em inglês (principal)
├── README.pt-BR.md              # Documentação em português
└── README.es.md                 # Documentação em espanhol
```

---

## 📚 Documentação

- [`documentation/pt-BR/setup_guide.md`](documentation/pt-BR/setup_guide.md) — Guia detalhado de instalação e build (Linux, Windows, VS Code e Antigravity).
- [`documentation/pt-BR/architecture.md`](documentation/pt-BR/architecture.md) — Arquitetura de raymarching SDF modular e referência dos objetos.
- [`documentation/academic/sdf-house-3d-specification.pdf`](documentation/academic/sdf-house-3d-specification.pdf) — Especificação acadêmica original (UCS).
- [`documentation/ARQUIVOS_DE_APOIO_IA.md`](documentation/ARQUIVOS_DE_APOIO_IA.md) — Relatório de inventário dos arquivos de apoio de IA.

---

## 🤖 Suporte a Agentes de IA e IDEs

- [`AGENTS.md`](AGENTS.md) — Instruções universais para agentes de IA.
- [`GEMINI.md`](GEMINI.md) — Ponte curta para o Antigravity.
- [`.github/copilot-instructions.md`](.github/copilot-instructions.md) — Contexto do GitHub Copilot e VS Code.
- [`.github/skills/build-and-verify/SKILL.md`](.github/skills/build-and-verify/SKILL.md) — Skill de build e verificação (compartilhada com o Antigravity via `.agents/skills.json`).

---

## 🎓 Contexto Acadêmico

- **Instituição:** Universidade de Caxias do Sul (UCS)
- **Disciplina:** Computação Gráfica (`FBI4007`) — 2025/4
- **Professor:** Alexandre E. Krohn Nascimento
- **Autor:** Rafael Rossa (`@bomrafinha`)

---

## 👤 Autoria e Créditos

Desenvolvido por **Rafael Rossa (`@bomrafinha`)**.

<p align="center">
  <a href="https://github.com/bomrafinha"><img src="https://img.shields.io/badge/GitHub-%23121011?style=plastic&logo=github&logoColor=white" alt="GitHub" /></a>
  <a href="https://www.linkedin.com/in/bomrafinha/"><img src="https://img.shields.io/badge/LinkedIn-%230077B5?style=plastic" alt="LinkedIn" /></a>
  <a href="https://www.youtube.com/bomrafinha"><img src="https://img.shields.io/badge/YouTube-%23FF0000?style=plastic&logo=youtube&logoColor=white" alt="YouTube" /></a>
  <a href="https://www.bomrafinha.dev"><img src="https://img.shields.io/badge/Blog-%23000000?style=plastic&logo=blogger&logoColor=white" alt="Blog" /></a>
</p>

---

## 📄 Licença

Distribuído sob a licença MIT. Veja [`LICENSE`](./LICENSE) para mais detalhes.
