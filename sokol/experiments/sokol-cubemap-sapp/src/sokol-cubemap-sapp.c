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
    sg_image img;
    sg_pass_action pass_action;
    sg_pipeline pip;
    sg_bindings bind;
} state;

static void init(void) {
    state.window_size.x = 800;
    state.window_size.y = 640;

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

    int w1, h1, n1;
    unsigned char *grass = stbi_load(
            GRASS1_PATH,
            &w1, &h1, &n1, 0); 
    size_t grass_face_size = sizeof(unsigned char) * w1 * h1 * n1;

    int w2, h2, n2;
    unsigned char *grass_top = stbi_load(
            GRASS_TOP_PATH,
            &w2, &h2, &n2, 0); 
    size_t grass_top_face_size = sizeof(unsigned char) * w2 * h2 * n2;

    int w3, h3, n3;
    unsigned char *dirt_bottom = stbi_load(
            GRASS_BOTTOM_PATH,
            &w3, &h3, &n3, 0); 
    size_t dirt_bottom_face_size = sizeof(unsigned char) * w2 * h2 * n2;

    assert(n1 == 4);
    assert(n2 == 4);
    assert(n3 == 4);
    assert(grass_face_size == grass_top_face_size);
    assert(grass_face_size == dirt_bottom_face_size);

    unsigned char *cubemap_data = calloc(6, grass_face_size);
    unsigned char *dest_ptr = cubemap_data;

    for (int i = 0; i < 6; i++) {
        if (i == 0 || i == 1 || i == 4 || i == 5) {
            memcpy(dest_ptr, grass, grass_face_size);
        } else if ( i == 2 ) {
            memcpy(dest_ptr, grass_top, grass_top_face_size);
        } else {
            memcpy(dest_ptr, dirt_bottom, dirt_bottom_face_size);
        }
        dest_ptr += grass_face_size;
    } 
    stbi_image_free(grass_top);
    stbi_image_free(grass);
    stbi_image_free(dirt_bottom);

    state.img = sg_make_image(&(sg_image_desc){
          .type = SG_IMAGETYPE_CUBE,
          .width = w1,
          .height = h1,
          .pixel_format = SG_PIXELFORMAT_RGBA8,
          .label = "cubemap-image",
          .data = {.ptr = cubemap_data, .size = 6 * grass_face_size, },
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
    mat44_t p = mat44_perspective_fov_rh(VECMATH_PI/3.0, state.window_size.x / state.window_size.y, 0.01, 10.0);
    mat44_t vp = mat44_mul_mat44(v, p);

    mat44_t m = mat44_identity(); //mat44_rotation_y(vm_radians(30.0f));
    mat44_t mvp = mat44_mul_mat44(m, vp);

    const vs_params_t vs_params = {
        .mvp = mvp,
    };

    sg_begin_pass(&(sg_pass) { .action = state.pass_action, .swapchain = sglue_swapchain() });
    sg_apply_pipeline(state.pip);
    sg_apply_bindings(&state.bind);

    { // TODO: moving this stuff to voxels
//        sg_apply_uniforms(UB_vs_params, &SG_RANGE(vs_params));
//        sg_draw(0, 36, 1);

        voxel_draw(vec3(0.0, 0.0, 0.0), vp);
        voxel_draw(vec3(1.0, -1.0, 1.0), vp);
    }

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
