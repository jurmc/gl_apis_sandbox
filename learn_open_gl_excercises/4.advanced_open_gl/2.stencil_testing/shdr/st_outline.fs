#version 330 core

out vec4 FragColor;

in vec3 vertexColor;
in vec2 uv;

uniform sampler2D ourTexture;

void main() {
    FragColor = vec4(0.9, 0.4, 0.1, 1.0);
}

