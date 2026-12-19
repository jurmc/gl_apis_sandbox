//------------------------------------------------------------------------------
@ctype mat4 mat44_t

@vs vs
in vec4 pos;
in vec4 color0;
in vec2 texcoord0;

out vec4 color;
out vec2 uv;

void main() {
    gl_Position = pos;
    color = color0;
    uv = texcoord0 * 3.0;
}
@end

@fs fs

in vec4 color;
in vec2 uv;
out vec4 frag_color;

void main() {
    frag_color = color;
}
@end

@program sokol_template vs fs
