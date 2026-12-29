# Arquitetura — SDF House 3D

## Conceito Principal: Raymarching SDF Modular

Em vez de rasterizar malhas triangulares tradicionais para paredes e móveis, o **SDF House 3D** desenha apenas um **quad em tela cheia** (4 vértices, 2 triângulos) na CPU e executa toda a renderização 3D dentro do **Fragment Shader GLSL** usando **Raymarching** sobre **Signed Distance Fields (SDF)**.

Para cada pixel da tela, um raio é lançado a partir de `iCameraPos` e avança passo a passo até atingir uma superfície (`dist < EPSILON`) ou ultrapassar `MAX_DIST`.

```mermaid
flowchart LR
    CPU["CPU (src/main.cpp)<br/>Janela, Câmera, Texturas"] -->|"Quad Fullscreen + Uniforms"| VS["Vertex Shader<br/>shaders/vertex.glsl"]
    VS --> FS["Fragment Shader Concatenado<br/>ShaderProgram"]
    Modules["Módulos GLSL<br/>common + casa + 10 objetos + texturas"] --> FS
    FS --> RM["Loop de Raymarching<br/>(máx. 300 passos)"]
    RM --> Shade["Normal + Bump +<br/>Shading Triplanar + Neblina + Gamma"]
```

## Concatenação Dinâmica de Shaders

A classe `ShaderProgram` (`src/ShaderProgram.cpp`) monta o fragment shader em tempo de inicialização:

1. Insere `#version 330 core` no topo.
2. Lê cada módulo listado em `modulePaths` em `src/main.cpp`, removendo BOM UTF-8 e diretivas `#version` individuais.
3. Anexa `shaders/scene_main.glsl` como ponto de entrada.

## Cena e Objetos

A planta da casa (`shaders/house_module.glsl`) combina paredes externas, divisórias internas, portas e janelas usando operações booleanas CSG (`opUnion`, `opSubtract`).

As texturas procedurais triplanares (`shaders/house_texture.glsl`) geram **alvenaria de tijolos** nas paredes e **porcelanato** no piso.

Os 10 módulos SDF de objetos mobiliados são:

| Módulo | Objeto | Primitiva(s) | Textura |
| :--- | :--- | :--- | :--- |
| `fridge_module.glsl` | Geladeira | Caixa | `fridge.jpg` |
| `stove_module.glsl` | Fogão (com 4 bocas) | Caixa + 4 Cilindros | `stove.jpg` |
| `sink_module.glsl` | Pia da cozinha | Caixa | `sink.jpg` |
| `cabinet_module.glsl` | Armário aéreo | Caixa | `cabinet.jpg` |
| `vanity_module.glsl` | Balcão do banheiro | Caixa | `vanity.jpg` |
| `bed_module.glsl` | Cama | Caixa | `bed.jpg` |
| `wardrobe_module.glsl` | Guarda-roupa | Caixa | `wardrobe.jpg` |
| `gas_module.glsl` | Botijão de gás | Cilindro | `gas.jpg` |
| `stool_module.glsl` | Banquinho | Cilindro | `stool.jpeg` |
| `box_module.glsl` | Caixa | Caixa | `box.png` |

## Iluminação e Materiais

- **Mapeamento triplanar** (`triplanarSample` em `shaders/objects_common.glsl`) evita distorções de UV em superfícies implícitas SDF.
- **Bump mapping procedural** perturba as normais com uma função de hash.
- **Normais de objetos rotacionados** (como o fogão rotacionado em 90°) são convertidas de volta para o espaço global antes da iluminação difusa.
- **Atmosfera e saída:** iluminação ambiente + difusa, neblina exponencial por distância e correção gamma (`pow(color, 1/2.2)`).

## Modos de Câmera

- **Modo Órbita** *(padrão)*: orbita ao redor de `orbitTarget` usando `W/A/S/D` para deslocar o alvo, `Q/E` para altura, botão direito ou setas para girar e scroll para zoom.
- **Modo Livre** *(alternar com `O`)*: movimenta a câmera diretamente pelo interior da casa.
- **Reset:** pressione `R` para voltar à posição inicial.
