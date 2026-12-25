#include "tiles.h"

#define TILES_NUM 10
#define TILE_SIZE 1

int gen_tiles(tile_t **t) {
    static tile_t tiles[TILES_NUM];
    for (int i = 0; i < TILES_NUM; i++) {
        tiles[i].pos.x = i*TILE_SIZE;
    }

    *t = tiles;
    return TILES_NUM;
}
