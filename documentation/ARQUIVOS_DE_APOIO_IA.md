# Relatório de Arquivos de Apoio para IA — SDF House 3D

> Gerado conforme `PADRAO_PROJETO_IA.md`.

## Ambiente Detectado e Modo Aplicado

- **Ambientes configurados:** **Paridade completa VS Code (GitHub Copilot) + Google Antigravity**.
- **Nível de cerimônia aplicado:** **Nível 2 — Intermediário** (projeto gráfico C++17 / OpenGL 3.3 com shaders GLSL modulares, build multiplataforma Linux + Windows e CI no GitHub Actions).

## O Que Foi Criado

| Onde (caminho relativo) | O que (tipo / nome) | Para que (objetivo) | Por que (evidência no projeto) |
| :--- | :--- | :--- | :--- |
| `AGENTS.md` | Instruções universais raiz | Fonte única de verdade para Antigravity e agentes compatíveis | Arquitetura SDF modular em GLSL, build Make/CMake e ciclo de vida OpenGL |
| `GEMINI.md` | Ponte curta para Antigravity | Redireciona para `AGENTS.md` com resumo dos 5 invariantes críticos | Evitar duplicação de regras |
| `.github/copilot-instructions.md` | Instruções globais do VS Code/Copilot | Paridade semântica com `AGENTS.md` | Suporte completo ao VS Code + GitHub Copilot |
| `.github/instructions/opengl-glsl.instructions.md` | Instrução escopada (`applyTo`) | Regras técnicas para `.cpp`, `.h` e `.glsl` | Evitar regressões em caminhos de assets, normais rotacionadas e cleanup OpenGL |
| `.agents/rules/opengl-glsl.md` | Regra escopada Antigravity | Espelho de `.github/instructions/opengl-glsl.instructions.md` | Paridade entre IDEs |
| `.github/skills/build-and-verify/SKILL.md` | Skill reutilizável | Roteiro de build e verificação de shaders/assets | Suportar Linux, Windows e CMake de forma reproduzível |
| `.agents/skills.json` | Referência única de skills | Aponta Antigravity para `.github/skills` | Não duplicar skills |
| `sdf-house-3d.code-workspace` | Workspace VS Code | Configuração portátil (caminhos relativos) com associações GLSL/C++17 | Uso direto no VS Code e Antigravity |
| `.vscode/*.json` | Tasks, launch, settings e IntelliSense | Build/debug Linux & Windows (Make/CMake/GDB) | Eliminação do projeto legado Code::Blocks (`.cbp`) |
| `.github/workflows/build.yml` | GitHub Actions CI | Compila automaticamente em `ubuntu-latest` e `windows-latest` | Garantir portabilidade real Linux + Windows |

## O Que Foi Intencionalmente Omitido

- **Banco de dados / skills de DB:** o projeto não utiliza banco de dados.
- **MCP (`mcp.json` / `mcp_config.json` / política MCP):** não há servidor MCP homologado necessário para este projeto.
- **Hooks `PreToolUse` / `PostToolUse`:** omitidos para não engessar um projeto acadêmico/portfólio pequeno sem operações destrutivas de banco/produção.
- **Múltiplos agentes especializados (`.github/agents/`):** omitidos conforme o critério de Nível 2 (anti-engessamento).

## Pendências ou Decisões em Aberto

- Nenhuma pendência estrutural nos arquivos de apoio.

## Validação Executada

- Validado junto ao build e checagem de JSON/links na etapa final de verificação.
