//------------------------------------------------------------------------------
@ctype mat4 mat44_t

@vs vs
layout(binding=0) uniform vs_params {
    mat4 mvp;
};

in vec3 pos0;
in vec3 color0;
in vec2 uv0;

out vec3 color;
out vec2 uv;

void main() {
    gl_Position = mvp * vec4(pos0, 1.0);
    color = color0;
    uv = uv0;
}
@end

@fs fs

in vec3 color;
in vec2 uv;
out vec4 frag_color;

void main() {
    frag_color = vec4(color, 1.0);
}
@end

@program sokol_cubemap vs fs
