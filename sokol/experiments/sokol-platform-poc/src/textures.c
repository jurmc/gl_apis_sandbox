#include "state.h"

#define VECMATH_GENERICS
#include "vecmath.h"
#include "sokol-platform-poc.glsl.h"

#include "sokol_gfx.h"

#include <stdint.h>

void init_textures(state_t *state) {
    // create a checkerboard texture and view
    uint32_t pixels[4*4] = {
        0xFFFFFFFF, 0xFF000000, 0xFFFFFFFF, 0xFF000000,
        0xFF000000, 0xFFFFFFFF, 0xFF000000, 0xFFFFFFFF,
        0xFFFFFFFF, 0xFF000000, 0xFFFFFFFF, 0xFF000000,
        0xFF000000, 0xFFFFFFFF, 0xFF000000, 0xFFFFFFFF,
    };
    sg_image img = sg_make_image(&(sg_image_desc){
        .width = 4,
        .height = 4,
        .data = SG_RANGE(pixels),
        .label = "texcube-image",
    });
    state->bind.views[VIEW_tex] = sg_make_view(&(sg_view_desc){
        .texture = { .image = img },
        .label = "texcube-texture-view",
    });
}

