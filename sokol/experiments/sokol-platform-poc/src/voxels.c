#include "voxels.h"

#include "sokol_gfx.h"
#include "sokol-platform-poc.glsl.h"

#include <stb/stb_image.h>

#include <assert.h>

#define TEX_WIDTH 64
#define TEX_HEIGHT 64
#define TEX_NUM_CHANNELS 4

static struct {
    sg_buffer vbuf;
    sg_buffer ibuf;
    sg_bindings bind;

    sg_view views[VX_ID_NUM];
} state;

static float vertices[] = {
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

static uint16_t indices[] = {
    0, 1, 2, 0, 2, 3, /* front */
    4, 5, 6, 4, 6, 7, /* back */
    8, 9, 10, 8, 10, 11, /* left */
    12, 13, 14, 12, 14, 15, /* right */
    16, 17, 18, 16, 18, 19, /* top */
    20, 21, 22, 20, 22, 23,/* bottom */
};

#define GRASS1_PATH "/home/jurmc/assets/itch.io/SBS_-_Sandbox_Style_Terrain_-_Texture_Pack/Textures/Grass/cubeGreen_4.png"

#define GRASS_TOP_PATH "/home/jurmc/assets/itch.io/SBS_-_Sandbox_Style_Terrain_-_Texture_Pack/Textures/Grass/cubeGreen_1-Top.png"
#define GRASS_BOTTOM_PATH "/home/jurmc/assets/itch.io/SBS_-_Sandbox_Style_Terrain_-_Texture_Pack/Textures/Dirt/cubeDirt_11.png"

#define DIRT_PATH "/home/jurmc/assets/itch.io/SBS_-_Sandbox_Style_Terrain_-_Texture_Pack/Textures/Dirt/cubeDirt_8.png"

#define DESERT_PATH "/home/jurmc/assets/itch.io/SBS_-_Sandbox_Style_Terrain_-_Texture_Pack/Textures/Desert/cubeDesert_1.png"
#define DESERT_TOP_PATH "/home/jurmc/assets/itch.io/SBS_-_Sandbox_Style_Terrain_-_Texture_Pack/Textures/Desert/cubeDesert_1-Top.png"

static config_entry_t config[] = {
    /* id, side face, top face, bottom face */
    {VX_ID_GRASS, GRASS1_PATH, GRASS_TOP_PATH, GRASS_BOTTOM_PATH},
    {VX_ID_DIRT, DIRT_PATH, DIRT_PATH, DIRT_PATH},
    {VX_ID_DESERT, DESERT_PATH, DESERT_TOP_PATH, DIRT_PATH},
};

void voxel_init() {
    state.vbuf = sg_make_buffer(&(sg_buffer_desc){
        .data = SG_RANGE(vertices),
        .label = "voxel-vertices"
    });

    state.ibuf = sg_make_buffer(&(sg_buffer_desc){
        .usage.index_buffer = true,
        .data = SG_RANGE(indices),
        .label = "voxel-indices"
    });

    for (int i = VX_ID_BEGIN; i < VX_ID_NUM; i++) {
        const size_t FACE_NUM_BYTES = sizeof(unsigned char) * TEX_WIDTH * TEX_HEIGHT * TEX_NUM_CHANNELS;
        int w, h, n;
        unsigned char *data_side = stbi_load(config[i].side, &w, &h, &n, 0);
        assert(data_side);
        assert(TEX_WIDTH == w); assert(TEX_HEIGHT == h); assert(TEX_NUM_CHANNELS == n);
        unsigned char *data_top = stbi_load(config[i].top, &w, &h, &n, 0);
        assert(data_top);
        assert(TEX_WIDTH == w); assert(TEX_HEIGHT == h); assert(TEX_NUM_CHANNELS == n);
        unsigned char *data_bottom = stbi_load(config[i].top, &w, &h, &n, 0);
        assert(data_bottom);
        assert(TEX_WIDTH == w); assert(TEX_HEIGHT == h); assert(TEX_NUM_CHANNELS == n);

        sg_image img = sg_make_image(&(sg_image_desc){
                .type = SG_IMAGETYPE_CUBE,
                .width = TEX_WIDTH,
                .height = TEX_HEIGHT,
                .pixel_format = SG_PIXELFORMAT_RGBA8,
                .usage.write_unsealed = true,
                });
        for (int j = 0; j < 6; j++) {
            unsigned char *data = data_side;
            if (2 == j) {
                data = data_top;
            } else if (3 == j) {
                data = data_bottom;
            }
            sg_write_image_unsealed(&(sg_write_image_desc){
                    .src.data = {
                        .ptr = data,
                        .size = FACE_NUM_BYTES,
                    },
                    .dst = {
                        .image = img,
                        .mip_level = 0,
                        .slice = j,
                    },
                    .size = {
                        .num_slices = 1,   
                    },
                    });
        }
        sg_seal_image(img);

        state.views[i] = sg_make_view(&(sg_view_desc){
                .texture = { .image = img, },
                .label = "tex-view",
                });

        stbi_image_free(data_side);
        stbi_image_free(data_top);
        stbi_image_free(data_bottom);

        state.bind.vertex_buffers[0] = state.vbuf;
        state.bind.index_buffer = state.ibuf;
        state.bind.samplers[SMP_smp] = sg_make_sampler(&(sg_sampler_desc){
                .min_filter = SG_FILTER_LINEAR,
                .mag_filter = SG_FILTER_LINEAR,
                .label = "cubemap-sampler",
                });
    }
}

void voxel_draw(voxel_id id, vec3_t pos, mat44_t vp) {
    mat44_t m = mat44_translation(pos.x, pos.y, pos.z);
    mat44_t mvp = mat44_mul_mat44(m, vp);
    vs_params_t vs_params = {
        .mvp = mvp,
    };

    state.bind.views[VIEW_tex] = state.views[id];
    sg_apply_bindings(&state.bind);
    sg_apply_uniforms(UB_vs_params, &SG_RANGE(vs_params));

    sg_draw(0, 36, 1);
}
