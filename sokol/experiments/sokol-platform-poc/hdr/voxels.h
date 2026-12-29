#pragma once

#define VECMATH_GENERICS
#include <vecmath.h>

#include <stdint.h>

typedef enum voxel_id : uint8_t {
    VX_ID_BEGIN,

    VX_ID_GRASS = VX_ID_BEGIN,
    VX_ID_DIRT,
    VX_ID_DESERT,

    VX_ID_NUM,
} voxel_id;


typedef struct config_entry_t {
   voxel_id id;
   const char *side;
   const char *top;
   const char *bottom;
} config_entry_t;

void voxel_init();

void voxel_draw(voxel_id id, vec3_t pos, mat44_t vp);
