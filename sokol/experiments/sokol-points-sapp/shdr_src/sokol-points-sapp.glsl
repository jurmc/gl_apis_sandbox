//------------------------------------------------------------------------------
@ctype vec2 vec2_t

@vs vs

layout(binding=0) uniform vs_params {
    vec2 mv;
};

in vec4 pos;
in vec4 color0;

out vec4 color;

void main() {
    gl_Position = pos;
    gl_Position.xy += mv;
    gl_PointSize = 5.0;
    color = vec4(0.7, 0.2, 0.3, 1.0);
}
@end

@fs fs

in vec4 color;
out vec4 frag_color;

void main() {
    frag_color = vec4(color);
}
@end

@program sokol_points vs fs
