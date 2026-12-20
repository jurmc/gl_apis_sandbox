#define SOKOL_IMPL
#define SOKOL_GLCORE
#include "sokol_app.h"
#include "sokol_gfx.h"
#include "sokol_log.h"
#include "sokol_glue.h"

#define VECMATH_GENERICS
#include "vecmath.h"
#include "sokol-textures-sapp.glsl.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

typedef struct win_resolution_t {
    int w, h;
} win_resolution_t;

static struct {
    vs_params_t vs_params;
    sg_pass_action pass_action;
    sg_pipeline pip;
    sg_bindings bind;
} state;

static void init(void) {
    sg_setup(&(sg_desc){
        .environment = sglue_environment(),
        .logger.func = slog_func,
    });

    //state.vs_params.model = mat44_identity();
    state.vs_params.model = mat44_rotation_y(VECMATH_PI/8.0);

    float vertices[] = {
        // pos                 // color              // uv
        -0.5f, -0.5f, -2.5f,  1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
         0.5f, -0.5f, -2.5f,  0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f,
         0.5f,  0.5f, -2.5f,  0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
        -0.5f,  0.5f, -2.5f,  1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f,
    };
    state.bind.vertex_buffers[0] = sg_make_buffer(&(sg_buffer_desc){
        .data = SG_RANGE(vertices),
        .label = "triangle-vertices"
    });

    // create an index buffer for the cube
    uint16_t indices[] = {
        0, 1, 2,
        0, 2, 3,
    };
    state.bind.index_buffer = sg_make_buffer(&(sg_buffer_desc){
        .usage.index_buffer = true,
        .data = SG_RANGE(indices),
        .label = "triangle-indices"
    });

    int w, h, n;
    int req_channels_num = 4;

    stbi_set_flip_vertically_on_load(true);
    unsigned char *data = stbi_load("/home/jurmc/karol.jpg", &w, &h, &n, req_channels_num);
    printf("w: %d, h: %d, n: %d\n", w, h, n);
    sg_image image = sg_make_image(&(sg_image_desc){
            .width = w,
            .height = h,
            .pixel_format = SG_PIXELFORMAT_RGBA8,
            .data = {
                    .ptr = data,
                    .size = (size_t)(w * h * req_channels_num),
                },
            .label = "jpg-image",
            });
    stbi_image_free(data);

    state.bind.views[VIEW_tex] = sg_make_view(&(sg_view_desc){
        .texture = { .image = image, },
        .label = "jpg-texture-view",
    });

    state.bind.samplers[SMP_smp] = sg_make_sampler(&(sg_sampler_desc){
                .min_filter = SG_FILTER_LINEAR,
                .mag_filter = SG_FILTER_LINEAR,
    });

    // a shader
    sg_shader shd = sg_make_shader(sokol_template_shader_desc(sg_query_backend()));

    // a pipeline state object
    state.pip = sg_make_pipeline(&(sg_pipeline_desc){
        .layout = {
            .attrs = {
                [ATTR_sokol_template_pos].format = SG_VERTEXFORMAT_FLOAT3,
                [ATTR_sokol_template_color0].format = SG_VERTEXFORMAT_FLOAT4,
                [ATTR_sokol_template_texcoord0].format = SG_VERTEXFORMAT_FLOAT2,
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
    sg_apply_uniforms(UB_vs_params, &SG_RANGE(state.vs_params));
    sg_draw(0, 6, 1);
    sg_end_pass();
    sg_commit();
}

static void cleanup(void) {
    sg_shutdown();
}

void input(const sapp_event* ev) {
    if (ev->type == SAPP_EVENTTYPE_RESIZED) {
        float w = ev->window_width;
        float h = ev->window_height;
        if (w > h) {
            float aspect = (float)ev->window_width/(float)ev->window_height;
            //state.vs_params.proj = mat44_ortho_rh(1.0*aspect, 1.0, 0.01, 10.0);
            state.vs_params.proj = mat44_perspective_fov_rh(VECMATH_PI/3.0, aspect, 0.01, 10.0f);
        } else {
            float aspect = (float)ev->window_height/(float)ev->window_width;
            //state.vs_params.proj = mat44_ortho_rh(1.0, 1.0*aspect, 0.01, 10.0);
            state.vs_params.proj = mat44_perspective_fov_rh(VECMATH_PI/3.0, aspect, 0.01, 10.0f);
        }
    }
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
        .window_title = "sokol-template-sapp",
        .icon.sokol_default = true,
        .logger.func = slog_func,
    };
}
