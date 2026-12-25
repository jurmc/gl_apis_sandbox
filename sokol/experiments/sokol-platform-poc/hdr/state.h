#pragma once

#include "tiles.h"

#define VECMATH_GENERICS
#include "vecmath.h"

#include "sokol_gfx.h"

typedef struct player_t {
    vec3_t pos;
    vec3_t vel;
} player_t;

typedef struct state_t {
    player_t player;

    int tiles_num;
    tile_t *tiles;

    float rx, ry;

    sg_pass_action pass_action;
    sg_pipeline pip;
    sg_bindings bind;
} state_t;

