#include "diamond.h"
#include "sokol_gfx.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define VECMATH_GENERICS
#include "vecmath.h"

#define NUM_RING_VERTICES 8 
#define NUM_VERTICES 2*NUM_RING_VERTICES 
#define NUM_LINES 2*NUM_RING_VERTICES
//                  inner ring joints    intra ring joints
#define NUM_INDICES 2*NUM_LINES        + 2*NUM_LINES

void gen_diamond(diamond_t* d) {
    static float v[1000];     // TODO: compute size?
    static uint16_t i[1000];  // TODO: compute size?
    size_t k = 0;
    size_t j = 0;
    size_t last = 0;

    float angle_beg = 0.0;
    float angle_end = 360.0;
    float angle_step = (angle_end-angle_beg)/NUM_RING_VERTICES;

    const int lower_tip_idx = 0;
    const int upper_tip_idx = 3;
    const int ring1_idx = upper_tip_idx + 3;
    const int ring2_idx = ring1_idx + 3*NUM_RING_VERTICES;
    const int ring3_idx = ring2_idx + 3*NUM_RING_VERTICES;

    int beg, end;

    // tips
    v[k++] = 0.0; v[k++] = 0.0; v[k++] = -0.7;
    v[k++] = 0.0; v[k++] = 0.0; v[k++] = 0.7;

    for (int r = 0; r < 3; ++r) {
        beg = k/3;
        end = beg + NUM_RING_VERTICES;
        float rad = 0.7 - 0.3 * abs(r-1);
        float z = 0.4*(r-1.0);
        for (int it = beg; it < end; ++it) {
            v[k++] = rad*cos(vm_radians(it * angle_step));
            v[k++] = rad*sin(vm_radians(it * angle_step));
            v[k++] = z;

            i[j++] = it; i[j++] = it+1;
            last = j-1;

            if (0 == r) {
                i[j++] = it; i[j++] = 0;
                i[j++] = it; i[j++] = it + NUM_RING_VERTICES;
            } else if (2 == r) {
                i[j++] = it; i[j++] = 1;
                i[j++] = it; i[j++] = it - NUM_RING_VERTICES;
            }
        }
        i[last] = beg;

    }

    size_t num_vertices = k/3;
    size_t num_indices = j;

    d->vertices = v;
    d->vertices_num = num_vertices;
    d->vertices_size = sizeof(float) * num_vertices * 3;
    d->indices = i;
    d->indices_num = num_indices;
    d->indices_size = sizeof(uint16_t) * num_indices;
}
