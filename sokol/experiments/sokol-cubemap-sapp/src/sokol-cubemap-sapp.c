#include "voxels.h"

#include "sokol_app.h"
#include "sokol_gfx.h"
#include "sokol_log.h"
#include "sokol_glue.h"

#define VECMATH_GENERICS
#include "vecmath.h"
#include "sokol-cubemap-sapp.glsl.h"

#include "stb/stb_image.h"

#include <assert.h>
#include <string.h>

static struct {
    vec2_t window_size;
    sg_pass_action pass_action;
    sg_pipeline pip;
} state;

static void init(void) {
    state.window_size.x = 800;
    state.window_size.y = 640;

    sg_setup(&(sg_desc){
        .environment = sglue_environment(),
        .logger.func = slog_func,
    });

    sg_shader shd = sg_make_shader(sokol_cubemap_shader_desc(sg_query_backend()));

    state.pip = sg_make_pipeline(&(sg_pipeline_desc){
        .layout = {
            .attrs = {
                [ATTR_sokol_cubemap_pos0].format = SG_VERTEXFORMAT_FLOAT3,
                [ATTR_sokol_cubemap_color0].format = SG_VERTEXFORMAT_FLOAT3,
                [ATTR_sokol_cubemap_uv0].format = SG_VERTEXFORMAT_FLOAT2,
            }
        },
        .shader = shd,
        .index_type = SG_INDEXTYPE_UINT16,
        .cull_mode = SG_CULLMODE_NONE,
        .depth = {
            .compare = SG_COMPAREFUNC_LESS_EQUAL,
            .write_enabled = true
        },
        .label = "sokol-template-sapp"
    });

    // default pass action
    state.pass_action = (sg_pass_action) {
        .colors[0] = { .load_action = SG_LOADACTION_CLEAR, .clear_value = { 0.2f, 0.2f, 0.2f, 1.0f } }
    };
    voxel_init();
}

static void frame(void) {
    static double t = 0;
    t += sapp_frame_duration();
    vec3_t cam_eye = {
        .x = 3.0 * sin(0.3*t+VECMATH_PI/2.0),
        .y = 3.0 * sin(t),
        .z = 4.0,
    };

    mat44_t v = mat44_look_at_rh(cam_eye, vec3(0.0, 0.0, 0.0), vec3(0.0, 1.0, 0.0));
    mat44_t p = mat44_perspective_fov_rh(VECMATH_PI/3.0, state.window_size.x / state.window_size.y, 0.01, 10.0);
    mat44_t vp = mat44_mul_mat44(v, p);

    sg_begin_pass(&(sg_pass) { .action = state.pass_action, .swapchain = sglue_swapchain() });
    sg_apply_pipeline(state.pip);

    voxel_draw(VX_ID_GRASS, vec3(0.0, 0.0, 0.0), vp);
    voxel_draw(VX_ID_DIRT, vec3(1.5, -1.5, 0.0), vp);
    voxel_draw(VX_ID_DESERT, vec3(0.0, 0.0, 2.5), vp);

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
    int window_width;                   // current window- and framebuffer sizes in pixels, always valid
    int window_height;

    if (SAPP_EVENTTYPE_RESIZED == ev->type) {
        state.window_size.x = ev->window_width; 
        state.window_size.y = ev->window_height;
    }
}

sapp_desc sokol_main(int argc, char* argv[]) {
    (void)argc; (void)argv;
    return (sapp_desc){
        .init_cb = init,
        .frame_cb = frame,
        .cleanup_cb = cleanup,
        .event_cb = input,
        .width = state.window_size.x,
        .height = state.window_size.y,
        .sample_count = 4,
        .window_title = "sokol-template-sapp",
        .icon.sokol_default = true,
        .logger.func = slog_func,
    };
}
