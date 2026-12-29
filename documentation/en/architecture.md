# Architecture — SDF House 3D

## Core Concept: Modular SDF Raymarching

Instead of rasterizing traditional triangle meshes for walls and furniture, **SDF House 3D** draws a single **fullscreen quad** (4 vertices, 2 triangles) on the CPU and performs the entire 3D scene rendering inside the **GLSL Fragment Shader** using **Raymarching** over **Signed Distance Fields (SDF)**.

For every pixel on the screen, a ray is cast from `iCameraPos` through the view frustum and marched step by step until it hits a surface (`dist < EPSILON`) or exceeds `MAX_DIST`.

```mermaid
flowchart LR
    CPU["CPU (src/main.cpp)<br/>Window, Camera, Textures"] -->|"Fullscreen Quad + Uniforms"| VS["Vertex Shader<br/>shaders/vertex.glsl"]
    VS --> FS["Concatenated Fragment Shader<br/>ShaderProgram"]
    Modules["GLSL Modules<br/>common + house + 10 objects + textures"] --> FS
    FS --> RM["Raymarching Loop<br/>(max 300 steps)"]
    RM --> Shade["Normal + Bump +<br/>Triplanar Shading + Fog + Gamma"]
```

## Dynamic Shader Concatenation

`ShaderProgram` (`src/ShaderProgram.cpp`) assembles the fragment shader at startup:

1. Prepends `#version 330 core`.
2. Loads each module listed in `modulePaths` inside `src/main.cpp`, stripping any UTF-8 BOM and individual `#version` directives.
3. Appends `shaders/scene_main.glsl` as the entry point.

## Scene & Objects

The house floor plan (`shaders/house_module.glsl`) combines outer walls, interior partitions, doors, and windows using CSG boolean operations (`opUnion`, `opSubtract`).

Procedural triplanar textures (`shaders/house_texture.glsl`) render **brick masonry** on walls and **porcelain tiles** on the floor.

The 10 furnished SDF object modules are:

| Module | Object | Primitive(s) | Texture |
| :--- | :--- | :--- | :--- |
| `fridge_module.glsl` | Refrigerator | Box | `fridge.jpg` |
| `stove_module.glsl` | Stove (with 4 burners) | Box + 4 Cylinders | `stove.jpg` |
| `sink_module.glsl` | Kitchen sink | Box | `sink.jpg` |
| `cabinet_module.glsl` | Wall cabinet | Box | `cabinet.jpg` |
| `vanity_module.glsl` | Bathroom vanity | Box | `vanity.jpg` |
| `bed_module.glsl` | Bed | Box | `bed.jpg` |
| `wardrobe_module.glsl` | Wardrobe | Box | `wardrobe.jpg` |
| `gas_module.glsl` | Gas cylinder | Cylinder | `gas.jpg` |
| `stool_module.glsl` | Stool | Cylinder | `stool.jpeg` |
| `box_module.glsl` | Box | Box | `box.png` |

## Lighting & Materials

- **Triplanar mapping** (`triplanarSample` in `shaders/objects_common.glsl`) avoids UV distortion on implicit SDF surfaces.
- **Detail bump mapping** perturbs surface normals with a procedural hash function.
- **Rotated object normals** (e.g., the 90°-rotated stove) are transformed back to world space before diffuse lighting.
- **Atmosphere & output:** ambient + directional diffuse shading, exponential distance fog, and gamma correction (`pow(color, 1/2.2)`).

## Camera Modes

- **Orbit Mode** *(default)*: orbits around `orbitTarget` using `W/A/S/D` to pan the target, `Q/E` to move vertically, right-click drag or arrow keys to rotate, and mouse wheel to zoom.
- **Free Mode** *(toggle with `O`)*: moves the camera directly through the house.
- **Reset:** press `R` to return to the initial viewpoint.
