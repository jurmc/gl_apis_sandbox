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
out vec3 uvw;

void main() {
    gl_Position = mvp * vec4(pos0, 1.0);
    color = color0;
    uvw = normalize(pos0.xyz);
}
@end

@fs fs
layout(binding=0) uniform textureCube tex;
layout(binding=0) uniform sampler smp;

in vec3 color;
in vec3 uvw;
out vec4 frag_color;

void main() {
    frag_color = texture(samplerCube(tex, smp), uvw);
    //frag_color = vec4(color, 1.0);
}
@end

@program sokol_cubemap vs fs
