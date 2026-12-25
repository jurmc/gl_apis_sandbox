#include "state.h"

#define VECMATH_GENERICS
#include "vecmath.h"
#include "sokol-platform-poc.glsl.h"

#include "sokol_gfx.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>
#include <stdint.h>

void init_textures(state_t *state) {
    // Texture from image (and view)
    int x, y, n;
    unsigned char *data = stbi_load(
            "/home/jurmc/assets/itch.io/SBS_-_Sandbox_Style_Terrain_-_Texture_Pack/Textures/Bricks/Stone Brick 9.png",
            &x, &y, &n, 0);

    sg_image img = sg_make_image(&(sg_image_desc){
            .width = x,
            .height = y,
            .data = {
                .ptr = data,
                .size = sizeof(unsigned char) * x * y * n,
            },
            .label = "brick-texture",
            });
    stbi_image_free(data);

    state->bind.views[VIEW_tex] = sg_make_view(&(sg_view_desc){
            .texture = { .image = img },
            .label = "bric-texture-view",
            });

//    // Checkerboard texture (and view)
//    uint32_t pixels[4*4] = {
//        0xFFFFFFFF, 0xFF000000, 0xFFFFFFFF, 0xFF000000,
//        0xFF000000, 0xFFFFFFFF, 0xFF000000, 0xFFFFFFFF,
//        0xFFFFFFFF, 0xFF000000, 0xFFFFFFFF, 0xFF000000,
//        0xFF000000, 0xFFFFFFFF, 0xFF000000, 0xFFFFFFFF,
//    };
//    sg_image img = sg_make_image(&(sg_image_desc){
//        .width = 4,
//        .height = 4,
//        .data = SG_RANGE(pixels),
//        .label = "texcube-image",
//    });
//    state->bind.views[VIEW_tex] = sg_make_view(&(sg_view_desc){
//        .texture = { .image = img },
//        .label = "texcube-texture-view",
//    });
}

