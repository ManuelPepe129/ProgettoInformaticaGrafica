# Progetto Informatica Grafica

A first-person maze game inspired by *The Shining*, built in C++ with OpenGL 3.3. Find the way out of the labyrinth, dodge or defeat the ghosts that haunt it, and earn a place on the leaderboard.

![A ghost coming down a corridor of the maze](docs/images/ghost.jpg)

Developed for the Computer Graphics course (*Informatica Grafica*, 02BHIOV) at Politecnico di Torino, academic year 2020/21.

| The maze | Main menu |
|---|---|
| ![Brick maze with props and on-screen counters](docs/images/maze.jpg) | ![Main menu](docs/images/menu.png) |

## Gameplay

You start with **3 lives** and **5 axes**. Reach the exit to save your name, time and points to the leaderboard.

| Event | Effect |
|---|---|
| Hit a ghost with an axe | +1 point, +2 axes |
| Pick up a candy | +1 life, +2 axes |
| Touch a ghost or get hit by its projectile | -1 life |
| Lose every life | Game over, the score is not saved |

32 ghosts patrol the corridors and shoot when you get close. A defeated ghost comes back after 15 seconds, faster than before.

### Controls

| Action | Keyboard and mouse | Gamepad |
|---|---|---|
| Move | `W` `A` `S` `D` | Left stick |
| Look around | Mouse | Right stick |
| Throw an axe | `1` | Left trigger (L2 / LT) |
| Back (menu) / quit (in game) | `Esc` | - |

In the menu, type your name and press `Enter` to start.

## Features

**Rendering**

- Phong lighting with one directional light, four point lights and a flashlight-style spotlight that follows the camera
- Hardware instancing: all copies of a model are drawn with a single call per mesh
- OBJ, glTF and GLB model loading, with textures or plain material colours
- On-screen text drawn from TrueType glyph textures

**Gameplay and engine**

- Rigid bodies with velocity, acceleration, gravity and energy-based throws
- Collision detection with axis-aligned boxes and bounding spheres
- Ghosts that patrol, shoot at the player and respawn
- Keyboard, mouse and gamepad input
- Menu with rules, credits and a leaderboard saved to file

## Dependencies

Everything is included in the repository, so there is nothing else to download.

| Library | Version | Used for |
|---|---|---|
| [GLFW](https://www.glfw.org/) | 3.3.2 | Window, OpenGL context and input |
| [glad](https://glad.dav1d.de/) | OpenGL 3.3 | OpenGL function loading |
| [GLM](https://github.com/g-truc/glm) | 0.9.9.8 | Vector and matrix maths |
| [Assimp](https://github.com/assimp/assimp) | 5.0 | 3D model loading |
| [FreeType](https://freetype.org/) | 2.10.4 | Font rendering |
| [Dear ImGui](https://github.com/ocornut/imgui) | 1.81 | Menu interface |
| [stb_image](https://github.com/nothings/stb) | 2.26 | Texture loading |

## Build and run

### Requirements

- Windows, 64-bit
- Visual Studio 2019 or 2022 with the **Desktop development with C++** workload
- A graphics card that supports OpenGL 3.3

Only the **Debug x64** configuration is supported, because the bundled Assimp library is a debug build. MinGW cannot link the bundled libraries.

```
git clone https://github.com/ManuelPepe129/ProgettoInformaticaGrafica.git
```

### Visual Studio

1. Open `ProgettoInformaticaGrafica.sln`.
2. If Visual Studio offers to retarget the project to a newer toolset, accept.
3. Select **Debug** and **x64**, then press `F5`.

### CMake

From the *x64 Native Tools Command Prompt for VS*, in the repository folder:

```
cmake -S . -B cmake-build-debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build cmake-build-debug
cd ProgettoInformaticaGrafica
..\cmake-build-debug\ProgettoInformaticaGrafica.exe
```

### CLion

1. In the CMake profile, choose the **Visual Studio** toolchain with the **Debug** build type.
2. In the run configuration, set the working directory to the inner `ProgettoInformaticaGrafica` folder.

> **The game closes immediately or reports a missing DLL?** Run it from the inner `ProgettoInformaticaGrafica` folder, which contains the DLLs and the `assets` folder.

## Project structure

```
├── CMakeLists.txt
├── ProgettoInformaticaGrafica.sln
├── Linking/                  Third-party headers and libraries
└── ProgettoInformaticaGrafica/
    ├── assets/               Models, textures, fonts and shaders
    └── src/
        ├── main.cpp          Level setup and game loop
        ├── algorithms/       Bounding volumes, trie, state flags
        ├── entities/         Player and enemies
        ├── graphics/         Shaders, meshes, models, lights, text
        ├── imgui/            Dear ImGui sources
        ├── io/               Keyboard, mouse, gamepad, camera
        ├── physics/          Rigid bodies and environment
        └── scenes/           Window, menu and game scene
```

## Authors

- Riccardo Malvicino s290338
- Manuel Pepe s281221
- Emanuele Zacheo s290260

## Credits

- [Learn OpenGL](https://learnopengl.com/), extensive tutorial resource for learning modern OpenGL, for the GLFW, GLAD, Assimp and FreeType sample code
- Michael Grieco for some code snippets
- Omar Cornut for Dear ImGui
- Sean Barrett for stb
- ["Sphere"](https://sketchfab.com/3d-models/sphere-cd4fa4a642a74c7ca6ee2e7b5340f76a) by [Giuliana Rizzo](https://sketchfab.com/darthgiu), licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
