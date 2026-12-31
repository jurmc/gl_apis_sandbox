#version 330 core

out vec4 FragColor;

in vec3 vertexColor;
in vec2 uv;

uniform sampler2D ourTexture;

void main() {
    //FragColor = vec4(vertexColor, 1.0);
    //FragColor = texture(ourTexture, uv);
    FragColor = vec4(vec3(gl_FragCoord.z), 1.0);
}

