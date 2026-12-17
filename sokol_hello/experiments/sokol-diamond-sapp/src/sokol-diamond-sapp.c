#include "mesh.h"
#define VECMATH_GENERICS
#define VECMATH_IMPLEMENTATION
#include "vecmath.h"

#define SOKOL_IMPL
#define SOKOL_GLCORE
#include "sokol_app.h"
#include "sokol_gfx.h"
#include "sokol_log.h"
#include "sokol_glue.h"
#include "sokol-diamond-sapp.glsl.h"

sg_primitive_type primitive_types[] = {SG_PRIMITIVETYPE_POINTS, SG_PRIMITIVETYPE_LINES, SG_PRIMITIVETYPE_TRIANGLES};
#define NUM_PRIMITIVE_TYPES sizeof(primitive_types)/sizeof(primitive_types[0])

sg_primitive_type sg_primitive_type_from_mesh_type(mesh_primitive_type_t type) {
    switch (type) {
        case MESH_PRIM_POINTS:
            return SG_PRIMITIVETYPE_POINTS;
            break;

        case MESH_PRIM_LINES:
            return SG_PRIMITIVETYPE_LINES;
            break;

        case MESH_PRIM_TRIANGLES:
            return SG_PRIMITIVETYPE_TRIANGLES;
            break;

        default:
            fprintf(stderr, "Invalid primitive type\n");
            exit(1);
    }
}

void switch_primitive_type();

static struct {
    mesh_primitive_type_t curr_primitive_type_idx; 

    sg_pass_action pass_action;

    sg_buffer vbuf;

    struct {
        sg_buffer ibuf;
        sg_pipeline pip;
        int num_elements;
    } prim[NUM_PRIMITIVE_TYPES];

} state;

mesh_t diamond;

static void init(void) {
    gen_diamond(&diamond);

    state.curr_primitive_type_idx = MESH_PRIM_POINTS;

    sg_setup(&(sg_desc){
        .environment = sglue_environment(),
        .logger.func = slog_func,
    });

    state.vbuf = sg_make_buffer(&(sg_buffer_desc){
        .data = {.ptr  = diamond.vertices, .size = diamond.vertices_size},
        .label = "diamond-vertices",
    });
    //
    // a shader
    sg_shader shd = sg_make_shader(sokol_diamond_shader_desc(sg_query_backend()));


    for (int i = 0; i < NUM_PRIMITIVE_TYPES-1; i++) { // TODO: why this stuff fails if i = MESH_PRIM_TRIANGLES
        sg_primitive_type prim_type = sg_primitive_type_from_mesh_type(i);
        // index buffer
        sg_buffer buff = sg_make_buffer(&(sg_buffer_desc){
                .usage.index_buffer = true,
                .data = {
                  .ptr = diamond.prim[prim_type].indices,
                  .size = diamond.prim[prim_type].indices_size,
                },
                .label = "diamond-indices",
                });
        if (SG_PRIMITIVETYPE_POINTS == prim_type) {
            state.prim[i].num_elements = diamond.vertices_num;
            state.prim[i].ibuf.id = SG_INVALID_ID;
        } else {
            state.prim[i].num_elements = diamond.prim[prim_type].indices_num;
            state.prim[i].ibuf = buff;
        }

        // pipeline
        state.prim[i].pip = sg_make_pipeline(&(sg_pipeline_desc){
                .layout = {
                    .attrs = {
                        [ATTR_sokol_diamond_pos].format = SG_VERTEXFORMAT_FLOAT3
                        }
                },
                .shader = shd,
                .index_type = (SG_PRIMITIVETYPE_POINTS == prim_type) ? SG_INDEXTYPE_NONE : SG_INDEXTYPE_UINT16,
                .primitive_type = prim_type,
                .cull_mode = SG_CULLMODE_NONE,
                .depth = {
                    .compare = SG_COMPAREFUNC_LESS_EQUAL,
                    .write_enabled = true
                },
                .label = "sokol-diamond-sapp"
                });
    }

    // default pass action
    state.pass_action = (sg_pass_action) {
        .colors[0] = { .load_action = SG_LOADACTION_CLEAR, .clear_value = { 0.2f, 0.2f, 0.2f, 1.0f } }
    };

    printf("prim type: %d\n", state.curr_primitive_type_idx);
}

static void frame(void) {
    // rotation
    static float time = 0;
    time += (float)(sapp_frame_duration());
    const mat44_t rot_x = mat44_rotation_x(VECMATH_PI/4.0);
    //const mat44_t rot_y = mat44_rotation_y(time/6.0);
    const mat44_t rot_z = mat44_rotation_z(time/6.0);
    const mat44_t rot = vm_mul(rot_z, rot_x);
    const vs_params_t vs_params = {
        .rot = rot,
    };

    sg_begin_pass(&(sg_pass) { .action = state.pass_action, .swapchain = sglue_swapchain() });
    sg_apply_pipeline(state.prim[state.curr_primitive_type_idx].pip);
    sg_apply_bindings(&(sg_bindings){
            .vertex_buffers[0] = state.vbuf,
            .index_buffer = state.prim[state.curr_primitive_type_idx].ibuf,
    });
    sg_apply_uniforms(UB_vs_params, &SG_RANGE(vs_params));
    sg_draw(0, state.prim[state.curr_primitive_type_idx].num_elements, 1);
    sg_end_pass();
    sg_commit();
}

static void cleanup(void) {
    sg_shutdown();
}

void input(const sapp_event* ev) {
    if (ev->type == SAPP_EVENTTYPE_KEY_UP && ev->key_code == SAPP_KEYCODE_ESCAPE) {
        sapp_quit();
    }
    if (ev->type == SAPP_EVENTTYPE_KEY_UP && ev->key_code == SAPP_KEYCODE_SPACE) {
        switch_primitive_type();
    }
}

sapp_desc sokol_main(int argc, char* argv[]) {
    (void)argc; (void)argv;
    return (sapp_desc){
        .init_cb = init,
        .frame_cb = frame,
        .cleanup_cb = cleanup,
        .event_cb = input,
        .width = 800,
        .height = 600,
        .sample_count = 4,
        .window_title = "sokol-diamond-sapp",
        .icon.sokol_default = true,
        .logger.func = slog_func,
    };
}

void switch_primitive_type() {
    state.curr_primitive_type_idx++;
    if (state.curr_primitive_type_idx > NUM_PRIMITIVE_TYPES-1) {
        state.curr_primitive_type_idx = 0;
    }
    printf("curr prim type: %d\n", state.curr_primitive_type_idx);
}
