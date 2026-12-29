#pragma once

#include "tiles.h"

#define VECMATH_GENERICS
#include "vecmath.h"

#include "sokol_gfx.h"

typedef struct player_t {
    vec3_t pos;
    vec3_t vel;
} player_t;

