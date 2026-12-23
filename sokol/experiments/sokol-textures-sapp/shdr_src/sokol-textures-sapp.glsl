//------------------------------------------------------------------------------
@ctype mat4 mat44_t

@vs vs
layout(binding=0) uniform vs_params {
    mat4 model;
    mat4 view;
    mat4 proj;
};

in vec4 pos0;
in vec4 color0;
in vec2 texcoord0;

out vec4 color;
out vec2 uv;

void main() {
    gl_Position = proj * view * model * pos0;
    color = color0;
    uv = texcoord0;
}
@end

@fs fs
layout(binding=1) uniform texture2D tex;
layout(binding=1) uniform sampler smp;

in vec4 color;
in vec2 uv;

out vec4 frag_color;

void main() {
    frag_color = texture(sampler2D(tex, smp), uv);
}
@end

@program sokol_template vs fs
