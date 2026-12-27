#include "sokol_app.h"
#include "sokol_gfx.h"
#include "sokol_log.h"
#include "sokol_glue.h"

#define VECMATH_GENERICS
#include "vecmath.h"
#include "sokol-cubemap-sapp.glsl.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

static struct {
    sg_image img;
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
        /* pos                 color        uvs */
        /* front: red */
        -1.0f, -1.0f,  1.0f, 1.0, 0.0, 0.0, 0.0, 0.0,
         1.0f, -1.0f,  1.0f, 1.0, 0.0, 0.0, 1.0, 0.0,
         1.0f,  1.0f,  1.0f, 1.0, 0.0, 0.0, 1.0, 1.0,
        -1.0f,  1.0f,  1.0f, 1.0, 0.0, 0.0, 0.0, 1.0,

        /* back: green */
        -1.0f, -1.0f, -1.0f, 0.0, 1.0, 0.0, 0.0, 0.0,
         1.0f, -1.0f, -1.0f, 0.0, 1.0, 0.0, 1.0, 0.0,
         1.0f,  1.0f, -1.0f, 0.0, 1.0, 0.0, 1.0, 1.0,
        -1.0f,  1.0f, -1.0f, 0.0, 1.0, 0.0, 0.0, 1.0,

        /* left: blue */
        -1.0f, -1.0f, -1.0f, 0.0, 0.0, 1.0, 0.0, 0.0,
        -1.0f,  1.0f, -1.0f, 0.0, 0.0, 1.0, 1.0, 0.0,
        -1.0f,  1.0f,  1.0f, 0.0, 0.0, 1.0, 1.0, 1.0,
        -1.0f, -1.0f,  1.0f, 0.0, 0.0, 1.0, 0.0, 1.0,

        /* right: yellow */
         1.0f, -1.0f, -1.0f, 1.0, 1.0, 0.0, 0.0, 0.0,
         1.0f, -1.0f,  1.0f, 1.0, 1.0, 0.0, 1.0, 0.0,
         1.0f,  1.0f,  1.0f, 1.0, 1.0, 0.0, 1.0, 1.0,
         1.0f,  1.0f, -1.0f, 1.0, 1.0, 0.0, 0.0, 1.0,

        /* top: vilolet */
        -1.0f,  1.0f, -1.0f, 1.0, 0.0, 1.0, 0.0, 0.0,
        -1.0f,  1.0f,  1.0f, 1.0, 0.0, 1.0, 1.0, 0.0,
         1.0f,  1.0f,  1.0f, 1.0, 0.0, 1.0, 1.0, 1.0,
         1.0f,  1.0f, -1.0f, 1.0, 0.0, 1.0, 0.0, 1.0,

        /* bottom: turquoise */
        -1.0f, -1.0f, -1.0f, 0.0, 1.0, 1.0, 0.0, 0.0,
        -1.0f, -1.0f,  1.0f, 0.0, 1.0, 1.0, 1.0, 0.0,
         1.0f, -1.0f,  1.0f, 0.0, 1.0, 1.0, 1.0, 1.0,
         1.0f, -1.0f, -1.0f, 0.0, 1.0, 1.0, 0.0, 1.0,
    };
    state.bind.vertex_buffers[0] = sg_make_buffer(&(sg_buffer_desc){
        .data = SG_RANGE(vertices),
        .label = "triangle-vertices"
    });

    // create an index buffer for the cube
    uint16_t indices[] = {
        0, 1, 2, 0, 2, 3, /* front */
        4, 5, 6, 4, 6, 7, /* back */
        8, 9, 10, 8, 10, 11, /* left */
        12, 13, 14, 12, 14, 15, /* right */
        16, 17, 18, 16, 18, 19, /* top */
        20, 21, 22, 20, 22, 23,/* bottom */
    };
    state.bind.index_buffer = sg_make_buffer(&(sg_buffer_desc){
        .usage.index_buffer = true,
        .data = SG_RANGE(indices),
        .label = "triangle-indices"
    });

    int w, h, n;
    unsigned char *data = stbi_load(
            "/home/jurmc/assets/itch.io/SBS_-_Sandbox_Style_Terrain_-_Texture_Pack/Textures/Bricks/Stone Brick 2.png",
            &w, &h, &n, 0); 
    size_t face_size = sizeof(unsigned char) * w * h * n;
    assert(n == 4);
    unsigned char *cubemap_data = calloc(6, face_size);
    unsigned char *dest_ptr = cubemap_data;
    for (int i = 0; i < 6; i++) {
        memcpy(dest_ptr, data, face_size);
        dest_ptr += face_size;
    } 
    stbi_image_free(data);
    state.img = sg_make_image(&(sg_image_desc){
          .type = SG_IMAGETYPE_CUBE,
          .width = w,
          .height = h,
          .pixel_format = SG_PIXELFORMAT_RGBA8,
          .label = "cubemap-image",
          .data = {.ptr = cubemap_data, .size = 6 * face_size, },
      });
    free(cubemap_data);

    state.bind.views[VIEW_tex] = sg_make_view(&(sg_view_desc){
          .texture = { .image = state.img },
          .label = "cubemap-view",
      });

    state.bind.samplers[SMP_smp] = sg_make_sampler(&(sg_sampler_desc){
            .min_filter = SG_FILTER_LINEAR,
            .mag_filter = SG_FILTER_LINEAR,
            .label = "cubemap-sampler"
            });

    // a shader
    sg_shader shd = sg_make_shader(sokol_cubemap_shader_desc(sg_query_backend()));

    // a pipeline state object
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
    mat44_t p = mat44_perspective_fov_rh(VECMATH_PI/3.0, 1.0, 0.01, 10.0);
    mat44_t vp = mat44_mul_mat44(v, p);

    mat44_t m = mat44_identity(); //mat44_rotation_y(vm_radians(30.0f));
    mat44_t mvp = mat44_mul_mat44(m, vp);

    const vs_params_t vs_params = {
        .mvp = mvp,
    };

    sg_begin_pass(&(sg_pass) { .action = state.pass_action, .swapchain = sglue_swapchain() });
    sg_apply_pipeline(state.pip);
    sg_apply_bindings(&state.bind);
    sg_apply_uniforms(UB_vs_params, &SG_RANGE(vs_params));
    sg_draw(0, 36, 1);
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
        .window_title = "sokol-template-sapp",
        .icon.sokol_default = true,
        .logger.func = slog_func,
    };
}
