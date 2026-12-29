#version 330 core

layout(location = 0) in vec2 position;

out vec2 v_TexCoord;

void main() {
    gl_Position = vec4(position, 0.0, 1.0);
    v_TexCoord = position * 0.5 + 0.5;
}
