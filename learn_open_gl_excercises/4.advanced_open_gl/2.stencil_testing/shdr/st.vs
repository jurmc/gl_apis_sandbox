#version 330 core

uniform mat4 mvp;

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
layout (location = 2) in vec2 aUv;

out vec3 vertexColor;
out vec2 uv;

void main()
{
    gl_Position = mvp * vec4(aPos.x, aPos.y, aPos.z, 1.0);
    vertexColor = aColor;
    uv = aUv;
}

