#include "sokol_app.h"
#include "sokol_gfx.h"
#include "sokol_log.h"
#include "sokol_glue.h"

#define VECMATH_GENERICS
#include "vecmath.h"
#include "sokol-depth-test-sapp.glsl.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

static struct {
    vec2_t screen;
    sg_pass_action pass_action;
    sg_pipeline pip;
    sg_bindings bind;
} state;

static void draw_cube(vec3_t pos, mat44_t vp);
static void draw_floor(mat44_t vp);

static const float vertices[] = {
    // pos               // color                // uv
    -0.5f, -0.5f, 0.5f,  1.0f, 0.0f, 0.0f, 1.0f, 0.0, 0.0,
     0.5f, -0.5f, 0.5f,  0.0f, 1.0f, 0.0f, 1.0f, 1.0, 0.0,
     0.5f,  0.5f, 0.5f,  0.0f, 0.0f, 1.0f, 1.0f, 1.0, 1.0,
    -0.5f,  0.5f, 0.5f,  0.0f, 1.0f, 1.0f, 1.0f, 0.0, 1.0,
};

static const uint16_t indices[] = {
    0, 1, 2,
    0, 2, 3};

static void init(void) {
    sg_setup(&(sg_desc){
        .environment = sglue_environment(),
        .logger.func = slog_func,
    });

    state.bind.vertex_buffers[0] = sg_make_buffer(&(sg_buffer_desc){
        .data = SG_RANGE(vertices),
        .label = "vertices"
    });

    state.bind.index_buffer = sg_make_buffer(&(sg_buffer_desc){
        .usage.index_buffer = true,
        .data = SG_RANGE(indices),
        .label = "indices"
    });

    int w, h, n;
    const int req_chan_num = 4;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* tex_data = stbi_load("/home/jurmc/assets/mettex.jpg", &w, &h, &n, req_chan_num);
    sg_image img = sg_make_image(&(sg_image_desc){
                .type = SG_IMAGETYPE_2D,
                .width = w,
                .height = h,
                .pixel_format = SG_PIXELFORMAT_RGBA8,
                .data = {.ptr = tex_data, .size = sizeof(unsigned char)*w*h*req_chan_num,},
                .label = "texture-image",
            });
    stbi_image_free(tex_data);
    sg_view tex_view = sg_make_view(&(sg_view_desc){
            .texture = { 
                .image = img,
            },
            .label = "tex-view",
            });
    state.bind.views[VIEW_tex] = tex_view;

    state.bind.samplers[SMP_smp] = sg_make_sampler(&(sg_sampler_desc){
            .min_filter = SG_FILTER_LINEAR,
            .mag_filter = SG_FILTER_LINEAR,
            });

    // a shader
    sg_shader shd = sg_make_shader(sokol_depth_test_shader_desc(sg_query_backend()));

    // a pipeline state object
    state.pip = sg_make_pipeline(&(sg_pipeline_desc){
        .layout = {
            .attrs = {
                [ATTR_sokol_depth_test_pos0].format = SG_VERTEXFORMAT_FLOAT3,
                [ATTR_sokol_depth_test_color0].format = SG_VERTEXFORMAT_FLOAT4,
                [ATTR_sokol_depth_test_uv0].format = SG_VERTEXFORMAT_FLOAT2,
            }
        },
        .shader = shd,
        .index_type = SG_INDEXTYPE_UINT16,
        .cull_mode = SG_CULLMODE_NONE,
        .depth = {
            .compare = SG_COMPAREFUNC_LESS_EQUAL,
            .write_enabled = true,
            //.compare = SG_COMPAREFUNC_ALWAYS,
            //.write_enabled = false,
        },
        .label = "sokol-template-sapp"
    });

    // default pass action
    state.pass_action = (sg_pass_action) {
        .colors[0] = { .load_action = SG_LOADACTION_CLEAR, .clear_value = { 0.2f, 0.2f, 0.2f, 1.0f } }
    };
}

static void frame(void) {

    sg_begin_pass(&(sg_pass) { .action = state.pass_action, .swapchain = sglue_swapchain() });
    sg_apply_pipeline(state.pip);
    sg_apply_bindings(&state.bind);

    float aspect = state.screen.x / state.screen.y;
    mat44_t proj = mat44_perspective_fov_rh(vm_radians(60.0f), aspect, 0.01, 10.0);
    mat44_t view = mat44_look_at_rh(vec3(0.0, 1.0, 3.0), vec3(0.0, -0.5, 0.0), vec3(0.0, 1.0, 0.0));
    mat44_t vp = mat44_mul_mat44(view, proj);
    draw_cube(vec3(-1.0, 0.0, 0.0), vp);
    draw_cube(vec3(-0.2, 0.0, -1.2), vp);
    draw_floor(vp);

    sg_end_pass();
    sg_commit();
}

static void cleanup(void) {
    sg_shutdown();
}

void input(const sapp_event* ev) {
    if (SAPP_KEYCODE_ESCAPE == ev->key_code) {
        sapp_quit();
    }

    if (SAPP_EVENTTYPE_RESIZED == ev->type) {
        state.screen = vec2(ev->window_width, ev->window_height);
    }
}

sapp_desc sokol_main(int argc, char* argv[]) {
    (void)argc; (void)argv;

    state.screen = vec2(800, 640);

    return (sapp_desc){
        .init_cb = init,
        .frame_cb = frame,
        .cleanup_cb = cleanup,
        .event_cb = input,
        .width = state.screen.x,
        .height = state.screen.y,
        .sample_count = 4,
        .gl = { .major_version = 4, .minor_version = 1 },
        .window_title = "sokol-template-sapp",
        .icon.sokol_default = true,
        .logger.func = slog_func,
    };
}

static void draw_cube(vec3_t pos, mat44_t vp) {
    mat44_t pos_trans = mat44_translation(pos.x, pos.y, pos.z);
    // For sides
    for (int i = 0; i < 4; i++) {
        mat44_t t = mat44_translation(0.0, 0.0, 1.0);
        mat44_t r = mat44_rotation_y(vm_radians(90.0f*i));
        mat44_t m = mat44_mul_mat44(r, t);
        m = mat44_mul_mat44(m, pos_trans);
        vs_params_t vs_params = {.mvp = mat44_mul_mat44(m, vp)};
        sg_apply_uniforms(UB_vs_params, &SG_RANGE(vs_params));
        sg_draw(0, 6, 1);
    }

    for (int i = 0; i < 2; i++) {
        mat44_t t = mat44_translation(0.0, 0.0, 1.0);
        mat44_t r = mat44_rotation_x(vm_radians(90.0f + (180.0f*i)));
        mat44_t m = mat44_mul_mat44(r, t);
        m = mat44_mul_mat44(m, pos_trans);
        vs_params_t vs_params = {.mvp = mat44_mul_mat44(m, vp)};
        sg_apply_uniforms(UB_vs_params, &SG_RANGE(vs_params));
        sg_draw(0, 6, 1);
    }
}

static void draw_floor(mat44_t vp) {
   mat44_t r = mat44_rotation_x(vm_radians(90.0f)); 
   mat44_t s = mat44_scaling(4.0, 4.0, 4.0);
   mat44_t m = mat44_mul_mat44(r, s);
   vs_params_t vs_params = {.mvp = mat44_mul_mat44(m, vp)};
    sg_apply_uniforms(UB_vs_params, &SG_RANGE(vs_params));
    sg_draw(0, 6, 1);
}
