/* @unit 0c0f78e8-0c0f7a38 @fill 00 */
#include "ps2_stage_props.h"
#include "ps2_math.h"
#include "ps2_main_state.h"
/* Round-start stage gates: two doors that slide apart once the round counter reaches 11, and their sequenced banner. */
typedef struct Model {
    char pad0[8];
    int handle;
    char padc[0x6c - 12];
    Vec3 position;
} Model;
typedef struct Object Object;
struct Object {
    signed char active, id;
    char pad2[2];
    void (*update)(Object *);
    char pad8[12];
    signed char phase, sub;
    char pad16[6];
    short timer;
    char pad1e[0xa8 - 0x1e];
    signed char visible;
    unsigned char mode;
    char padaa[2];
    short flags;
    char padae[18];
    int count;
    Model *parts[2];
};
extern SceneState scene_state;
extern UvScrollStep stage_round_gate_banner_uv_scroll[];
extern int common_model_bank;
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Object *);
extern void mesh_shift_uv_with_wrap(int, UvScrollStep *);

void stage_round_gate_slide_tick(Object *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
    }
    switch (e->sub) {
    case 0:
        if (scene_state.page >= 11)
            e->sub++;
        break;
    default: {
        Model *left = e->parts[1];
        left->position.y -= 1.0f;
        {
            Model *right = e->parts[0];
            right->position.y += 1.0f;
        }
        if (scene_state.page >= 12)
            object_destroy_and_unlink(e);
        break;
    }
    }
}

void stage_spawn_round_gate(void)
{
    Object *e;
    int i;
    if ((e = object_create_with_initializer(5, 0, 2)) != 0) {
        for (i = 0; i < e->count; i++)
            model_bank_bind_single_part(e->parts[i], 0, i + 7, common_model_bank);
        e->visible = 1;
        e->flags = 15;
        e->mode = 128;
        e->id = -1;
        e->update = stage_round_gate_slide_tick;
    }
}

void stage_round_gate_banner_tick(Object *e)
{
    unsigned char *round;
    switch (e->phase) {
    case 0:
        e->phase++;
    }
    mesh_shift_uv_with_wrap(e->parts[0]->handle, &stage_round_gate_banner_uv_scroll[0]);
    round = &scene_state.page;
    switch (e->sub) {
    case 0:
        if (*round >= 11) {
            e->sub++;
            e->timer = scene_state.count;
        }
        break;
    default:
        if (*round >= 12)
            object_destroy_and_unlink(e);
        break;
    }
}
