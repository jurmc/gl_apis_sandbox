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
    gl_PointSize = 5.0;
    color = color0;
    uv = texcoord0 * 3.0;
}
@end

@fs fs

in vec4 color;
in vec2 uv;
out vec4 frag_color;

void main() {
    frag_color = vec4(1.0, 1.0, 1.0, 1.0);
}
@end

@program sokol_points vs fs
