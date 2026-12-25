#pragma once
#define VECMATH_GENERICS
#include "vecmath.h"

typedef struct tile_t {
    vec3_t pos;
} tile_t;

int gen_tiles(tile_t **tiles);

