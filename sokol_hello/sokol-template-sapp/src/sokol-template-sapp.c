#define SOKOL_IMPL
#define SOKOL_GLCORE
#include "sokol_app.h"
#include "sokol_gfx.h"
#include "sokol_log.h"
#include "sokol_glue.h"

#define VECMATH_GENERICS
#include "vecmath.h"
#include "sokol-template-sapp.glsl.h"

static struct {
    sg_pass_action pass_action;
    sg_pipeline pip;
    sg_bindings bind;
} state;

static void init(void) {
    sg_setup(&(sg_desc){
        .environment = sglue_environment(),
        .logger.func = slog_func,
    });

    float vertices[] = {
        // pos                 // color
        -0.5f, -0.5f, 0.5f,  1.0f, 0.0f, 0.0f, 1.0f,
         0.5f, -0.5f, 0.5f,  0.0f, 1.0f, 0.0f, 1.0f,
         0.0f,  0.5f, 0.5f,  0.0f, 0.0f, 1.0f, 1.0f,
    };
    state.bind.vertex_buffers[0] = sg_make_buffer(&(sg_buffer_desc){
        .data = SG_RANGE(vertices),
        .label = "triangle-vertices"
    });

    // create an index buffer for the cube
    uint16_t indices[] = { 0, 1, 2 };
    state.bind.index_buffer = sg_make_buffer(&(sg_buffer_desc){
        .usage.index_buffer = true,
        .data = SG_RANGE(indices),
        .label = "triangle-indices"
    });

    // a shader
    sg_shader shd = sg_make_shader(sokol_template_shader_desc(sg_query_backend()));

    // a pipeline state object
    state.pip = sg_make_pipeline(&(sg_pipeline_desc){
        .layout = {
            .attrs = {
                [ATTR_sokol_template_pos].format = SG_VERTEXFORMAT_FLOAT3,
                [ATTR_sokol_template_color0].format = SG_VERTEXFORMAT_FLOAT4,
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
}

static void frame(void) {
    sg_begin_pass(&(sg_pass) { .action = state.pass_action, .swapchain = sglue_swapchain() });
    sg_apply_pipeline(state.pip);
    sg_apply_bindings(&state.bind);
    sg_draw(0, 3, 1);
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
        .gl = { .major_version = 4, .minor_version = 1 },
        .window_title = "sokol-template-sapp",
        .icon.sokol_default = true,
        .logger.func = slog_func,
    };
}
