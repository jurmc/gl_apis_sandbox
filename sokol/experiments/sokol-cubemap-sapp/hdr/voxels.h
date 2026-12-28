#pragma once

#define VECMATH_GENERICS
#include <vecmath.h>

#include <stdint.h>

#define GRASS1_PATH "/home/jurmc/assets/itch.io/SBS_-_Sandbox_Style_Terrain_-_Texture_Pack/Textures/Grass/cubeGreen_4.png"

#define GRASS_TOP_PATH "/home/jurmc/assets/itch.io/SBS_-_Sandbox_Style_Terrain_-_Texture_Pack/Textures/Grass/cubeGreen_1-Top.png"
#define GRASS_BOTTOM_PATH "/home/jurmc/assets/itch.io/SBS_-_Sandbox_Style_Terrain_-_Texture_Pack/Textures/Dirt/cubeDirt_11.png"

typedef enum VOXEL_ID : uint8_t {
    VX_ID_BEGIN,

    VX_ID_GRASS = VX_ID_BEGIN,
    VX_ID_DIRT,

    VX_ID_END = VX_ID_DIRT,
    VX_ID_NUM = VX_ID_DIRT,
} VOXEL_ID;


typedef struct config_entry_t {
   VOXEL_ID id;
   const char *side;
   const char *top;
   const char *bottom;
} config_entry_t;

void voxel_init();

void voxel_draw(vec3_t pos, mat44_t vp);
