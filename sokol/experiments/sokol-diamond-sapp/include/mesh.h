#include <stddef.h>
#include <stdint.h>

typedef enum: uint8_t {
    MESH_PRIM_POINTS,
    MESH_PRIM_LINES,
    MESH_PRIM_TRIANGLES,
    MESH_PRIM_NUM,
} mesh_primitive_type_t;

typedef struct mesh_s {
    float *vertices;
    size_t vertices_num;
    size_t vertices_size;

    struct {
        uint16_t *indices;
        size_t indices_num;
        size_t indices_size;
    } prim[MESH_PRIM_NUM];
} mesh_t;

void gen_diamond(mesh_t* d);
