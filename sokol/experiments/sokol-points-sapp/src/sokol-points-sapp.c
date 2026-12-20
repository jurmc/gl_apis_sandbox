#define SOKOL_IMPL
#define SOKOL_GLCORE

#include "sokol_app.h"
#include "sokol_gfx.h"
#include "sokol_log.h"
#include "sokol_glue.h"
#define VECMATH_GENERICS
#include "vecmath.h"
#include "sokol-points-sapp.glsl.h"

#define NUM_X 16
#define NUM_Y 8 
#define NUM_VERTICES NUM_X * NUM_Y

// helper functions prototypes
void gen_vertices();

typedef struct {
    float x, y;
    //uint32_t color;
} vertex_t;

static struct {
    sg_pass_action pass_action;
    sg_pipeline pip;
    sg_bindings bind;
    vertex_t vertices[NUM_VERTICES];
} state;

static void init(void) {
    sg_setup(&(sg_desc){
        .environment = sglue_environment(),
        .logger.func = slog_func,
    });

    gen_vertices();

    state.bind.vertex_buffers[0] = sg_make_buffer(&(sg_buffer_desc){
        .data = SG_RANGE(state.vertices),
        .label = "vertices"
    });

    // a shader
    sg_shader shd = sg_make_shader(sokol_points_shader_desc(sg_query_backend()));

    // a pipeline state object
    state.pip = sg_make_pipeline(&(sg_pipeline_desc){
        .layout = {
            .attrs = {
                [ATTR_sokol_points_pos].format = SG_VERTEXFORMAT_FLOAT2,
         //       [ATTR_sokol_points_color0].format = SG_VERTEXFORMAT_UBYTE4N,
            }
        },
        .primitive_type = SG_PRIMITIVETYPE_POINTS,
        .index_type = SG_INDEXTYPE_NONE,
        .shader = shd,
        .cull_mode = SG_CULLMODE_NONE,
        .depth = {
            .compare = SG_COMPAREFUNC_LESS_EQUAL,
            .write_enabled = true
        },
        .label = "sokol-points-sapp"
    });

    // default pass action
    state.pass_action = (sg_pass_action) {
        .colors[0] = { .load_action = SG_LOADACTION_CLEAR, .clear_value = { 0.0f, 0.0f, 0.0f, 1.0f } }
    };
}

static void frame(void) {
    static double t = 0;
    float frame_dur = sapp_frame_duration(); 
    t += frame_dur;

    float mvx = 0.2 * cos(t);
    float mvy = 0.2 * sin(t/2.0);
    vs_params_t vs_params = {.mv = {mvx, mvy}};


    sg_begin_pass(&(sg_pass) { .action = state.pass_action, .swapchain = sglue_swapchain() });
    sg_apply_pipeline(state.pip);
    sg_apply_bindings(&state.bind);
    sg_apply_uniforms(UB_vs_params, &SG_RANGE(vs_params));
    sg_draw(0, sizeof(state.vertices), 1);
    sg_end_pass();
    sg_commit();
}

static void cleanup(void) {
    sg_shutdown();
}

void input(const sapp_event* ev) {
    if (ev->key_code == SAPP_KEYCODE_ESCAPE) {
        sapp_quit();
    }
}

sapp_desc sokol_main(int argc, char* argv[]) {
    (void)argc; (void)argv;
    return (sapp_desc){
        .init_cb = init,
        .frame_cb = frame,
        .cleanup_cb = cleanup,
        .event_cb = input,
        .width = 800,
        .height = 600,
        .sample_count = 4,
        .window_title = "sokol-points-sapp",
        .icon.sokol_default = true,
        .logger.func = slog_func,
    };
}

void gen_vertices() {
    float dx = 1.0 / NUM_X;
    float dy = 1.0 / NUM_Y;
    float offset_x = -dx * (NUM_X/2.0);
    float offset_y = -dy * (NUM_Y/2.0);
    
    int i = 0;
    for (int y = 0; y < NUM_Y; y++) {
        for (int x = 0; x < NUM_X; x++) {
            assert(i < NUM_VERTICES);
            vertex_t *vtx = &state.vertices[i++];
            vtx->x = x * dx + offset_x; 
            vtx->y = y * dy + offset_y;
            //vtx->color = 0xffffffff;
        }
    }
    assert(NUM_VERTICES == i);
}
