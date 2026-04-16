# Galacta — Space Invaders Clone
### Game Engine Foundations | GAM531 | Final Project
### OpenGL 3.3 Core · C++17 · GLSL 330

## Features
- 1800×1200 orthographic top-down view
- 5×11 alien swarm with accelerating side-to-side movement
- UFO that flies across the top and fires bullets
- 4 destructible pixel-block shields (Red, Green, Blue, Grey)
- Player ship with 4-way movement (Arrow keys)
- Green player bullets / Orange enemy bullets
- Score & Lives displayed via a custom 3×5 pixel-font engine
- Game Over screen with circular-arrow restart button (click or Enter)
- Retro sound effects via macOS `afplay` (Ping / Pop / Blow)

## Dependencies
| Library | Source |
|---------|--------|
| GLAD    | Bundled under `glad/` |
| GLM     | Bundled under `glm/`  |
| GLFW 3  | `brew install glfw`   |

## Build & Run
```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build --target Galacta
./build/Galacta
```

## Controls
| Key | Action |
|-----|--------|
| Arrow Keys | Move ship |
| Space | Fire bullet (0.5 s cooldown) |
| ESC | Quit |
| Enter / Click ↺ | Restart (on Game Over screen) |
