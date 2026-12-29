#include "state.h"
#include "tiles.h"
#include "voxels.h"

#include "sokol_app.h"
#include "sokol_gfx.h"
#include "sokol_log.h"
#include "sokol_glue.h"

#define VECMATH_GENERICS
#include "vecmath.h"

#include "sokol-platform-poc.glsl.h"

#include <stdint.h>
#include <assert.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGTH 640

static struct {
    player_t player;

    int tiles_num;
    tile_t *tiles;

    vec2_t resolution;

    sg_pass_action pass_action;
    sg_pipeline pip;
} state;

typedef struct {
    float x, y, z;
    int16_t u, v;
} vertex_t;

static vs_params_t compute_vsparams(float tx, float rx, float ry);

static void init(void) {
    // TODO: visualize player
    state.player = (player_t){
        .pos = {0.0, 0.0, 0.0},
        .vel = {0.0, 0.0, 0.0},
    };

    state.resolution = vec2(SCREEN_WIDTH, SCREEN_HEIGTH);

    state.tiles_num = gen_tiles(&state.tiles);

    sg_setup(&(sg_desc){
        .environment = sglue_environment(),
        .logger.func = slog_func,
    });

    voxel_init();

    sg_shader shd = sg_make_shader(platform_shader_desc(sg_query_backend()));

    state.pip = sg_make_pipeline(&(sg_pipeline_desc){
        .layout = {
            .attrs = {
                [ATTR_platform_pos0].format = SG_VERTEXFORMAT_FLOAT3,
                [ATTR_platform_color0].format = SG_VERTEXFORMAT_FLOAT3,
                [ATTR_platform_uv0].format = SG_VERTEXFORMAT_FLOAT2,
            }
        },
        .shader = shd,
        .index_type = SG_INDEXTYPE_UINT16,
        .cull_mode = SG_CULLMODE_NONE,
        .depth = {
            .compare = SG_COMPAREFUNC_LESS_EQUAL,
            .write_enabled = true
        },
        .label = "texcube-pipeline"
    });

    // default pass action
    state.pass_action = (sg_pass_action) {
        .colors[0] = { .load_action = SG_LOADACTION_CLEAR, .clear_value = { 0.2f, 0.2f, 0.2f, 1.0f } }
    };
}

void input(const sapp_event* evt) {
    if (evt->key_code == SAPP_KEYCODE_ESCAPE) {
        sapp_quit();
    }
}

static void frame(void) {
    static float t;
    t += (float)(sapp_frame_duration());

    float eye_x = 4.0 * sin(0.3 * t);
    float eye_y = 3.5;
    float eye_z = -16.0 - 4.0 * sin(0.1*t);

    mat44_t view = mat44_look_at_rh(vec3(eye_x, eye_y, eye_z), vec3(+8.0, 0.0, 0.0), vec3(0.0, 1.0, 0.0));
    mat44_t proj = mat44_perspective_fov_rh(VECMATH_PI/3.0, state.resolution.x/state.resolution.y, 0.01, 100.0);
    mat44_t view_proj = vm_mul(view, proj);

    sg_begin_pass(&(sg_pass) { .action = state.pass_action, .swapchain = sglue_swapchain() });
    sg_apply_pipeline(state.pip);

    for (int i = 0; i < state.tiles_num; i++) {
        tile_t t = state.tiles[i]; 
        t.pos.x *= 2.5;
        voxel_draw(VX_ID_GRASS, t.pos, view_proj);
    }
    sg_end_pass();
    sg_commit();
}

static void cleanup(void) {
    sg_shutdown();
}

sapp_desc sokol_main(int argc, char* argv[]) {
    (void)argc; (void)argv;
    return (sapp_desc){
        .init_cb = init,
        .frame_cb = frame,
        .cleanup_cb = cleanup,
        .event_cb = input,
        .width = SCREEN_WIDTH,
        .height = SCREEN_HEIGTH,
        .sample_count = 4,
        .window_title = "texcube-sapp.c",
        .icon.sokol_default = true,
        .logger.func = slog_func,
        // NOTE: this is just a test for using the 'set-main-loop' method
        // in the sokol-app Emscripten backend
        .html5.use_emsc_set_main_loop = true,
    };
}
