# Arquitectura — SDF House 3D

## Concepto Principal: Raymarching SDF Modular

En lugar de rasterizar mallas triangulares tradicionales para paredes y muebles, **SDF House 3D** dibuja únicamente un **quad en pantalla completa** (4 vértices, 2 triángulos) en la CPU y realiza todo el renderizado 3D dentro del **Fragment Shader GLSL** usando **Raymarching** sobre **Signed Distance Fields (SDF)**.

Para cada píxel de la pantalla, se lanza un rayo desde `iCameraPos` y avanza paso a paso hasta intersectar una superficie (`dist < EPSILON`) o superar `MAX_DIST`.

```mermaid
flowchart LR
    CPU["CPU (src/main.cpp)<br/>Ventana, Cámara, Texturas"] -->|"Quad Fullscreen + Uniforms"| VS["Vertex Shader<br/>shaders/vertex.glsl"]
    VS --> FS["Fragment Shader Concatenado<br/>ShaderProgram"]
    Modules["Módulos GLSL<br/>common + casa + 10 objetos + texturas"] --> FS
    FS --> RM["Bucle de Raymarching<br/>(máx. 300 pasos)"]
    RM --> Shade["Normal + Bump +<br/>Shading Triplanar + Niebla + Gamma"]
```

## Concatenación Dinámica de Shaders

`ShaderProgram` (`src/ShaderProgram.cpp`) ensambla el fragment shader al iniciar:

1. Inserta `#version 330 core` al principio.
2. Lee cada módulo de `modulePaths` en `src/main.cpp`, eliminando el BOM UTF-8 y las directivas `#version` individuales.
3. Añade `shaders/scene_main.glsl` como punto de entrada.

## Escena y Objetos

El plano de la casa (`shaders/house_module.glsl`) combina paredes exteriores, divisiones interiores, puertas y ventanas mediante operaciones booleanas CSG (`opUnion`, `opSubtract`).

Las texturas procedurales triplanares (`shaders/house_texture.glsl`) generan **ladrillos** en las paredes y **porcelanato** en el suelo.

Los 10 módulos SDF de mobiliario son:

| Módulo | Objeto | Primitiva(s) | Textura |
| :--- | :--- | :--- | :--- |
| `fridge_module.glsl` | Refrigerador | Caja | `fridge.jpg` |
| `stove_module.glsl` | Estufa (4 hornallas) | Caja + 4 Cilindros | `stove.jpg` |
| `sink_module.glsl` | Fregadero | Caja | `sink.jpg` |
| `cabinet_module.glsl` | Alacena | Caja | `cabinet.jpg` |
| `vanity_module.glsl` | Mueble de baño | Caja | `vanity.jpg` |
| `bed_module.glsl` | Cama | Caja | `bed.jpg` |
| `wardrobe_module.glsl` | Armario | Caja | `wardrobe.jpg` |
| `gas_module.glsl` | Cilindro de gas | Cilindro | `gas.jpg` |
| `stool_module.glsl` | Taburete | Cilindro | `stool.jpeg` |
| `box_module.glsl` | Caja | Caja | `box.png` |

## Iluminación y Materiales

- **Mapeo triplanar** (`triplanarSample` en `shaders/objects_common.glsl`) evita distorsiones UV en superficies implícitas SDF.
- **Bump mapping procedural** perturba las normales con una función hash.
- **Normales de objetos rotados** (como la estufa rotada 90°) se transforman de vuelta al espacio global antes de la iluminación difusa.
- **Atmósfera y salida:** luz ambiente + difusa, niebla exponencial y corrección gamma (`pow(color, 1/2.2)`).

## Modos de Cámara

- **Modo Órbita** *(predeterminado)*: orbita alrededor de `orbitTarget` usando `W/A/S/D`, `Q/E`, clic derecho o flechas para rotar y rueda del ratón para zoom.
- **Modo Libre** *(alternar con `O`)*: mueve la cámara directamente dentro de la casa.
- **Reiniciar:** pulsa `R` para volver al punto de vista inicial.
