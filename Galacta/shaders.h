#ifndef SHADERS_H
#define SHADERS_H

// ================= VERTEX SHADER =================
// Transforms 2D positions using model and projection matrices.
// Passes through no interpolated attributes — color is set per-draw via uniform.
const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec2 aPos;

uniform mat4 projection;
uniform mat4 model;

void main() {
    gl_Position = projection * model * vec4(aPos, 0.0, 1.0);
}
)";

// ================= FRAGMENT SHADER =================
// Outputs a solid color provided by a uniform.
const char* fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;

uniform vec3 color;

void main() {
    FragColor = vec4(color, 1.0);
}
)";

#endif // SHADERS_H
