/* @unit 0c0cfe24-0c0cff96 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_stage.h"
/* Stage object spawning from 28-byte descriptors, plus the state setter. */
typedef Ang3s Angles;
typedef struct {
    signed char tag, player;
    signed char team;
    char gap3;
    int owner;
    char gap8[13];
    signed char state;
    char gap16[5];
    signed char layer;
    short timer;
    char gap1e[34];
    Vec3 scale;
    char gap4c[92];
    signed char visible;
    signed char draw_mode;
    char gapaa[2];
    short flags;
    char gapae[124];
    Angles angles;
    char gap130[748];
    unsigned char kind;
} FlashObject;

typedef struct {
    int owner;
    int type;
    int model;
    signed char team;
    int layer;
    int slot;
    int anim;
} SpawnDesc;


extern int common_model_bank;
extern StageControl stage_control;
int model_bank_get_part_count(int, int);
FlashObject *object_create_with_initializer(int, int, int);
int model_bank_bind_object_parts(FlashObject *, int, int);
FlashObject *object_list_insert_end(int, int);
void collision_body_config_set(FlashObject *, int, int, int, int, int, int, int);
int mesh_stream_begin_edit(int, int);
int mesh_stream_next_record(void);
int mesh_stream_write_uv_pair(int, int);

FlashObject *stage_spawn_object_from_desc(SpawnDesc *desc)
{
    FlashObject *obj;

    if (desc->model >= 0) {
        obj = object_create_with_initializer(
            desc->type, 0, model_bank_get_part_count(desc->model, common_model_bank));
        if (obj) {
            model_bank_bind_object_parts(obj, desc->model, common_model_bank);
            obj->flags = 15;
            obj->draw_mode = 33;
        }
    } else {
        obj = object_list_insert_end(desc->type, 0);
        if (obj) {
            obj->flags = 15;
        }
    }
    if (obj) {
        obj->owner = desc->owner;
        obj->team = desc->team;
        obj->player = -1;
        obj->layer = desc->layer;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        if (desc->anim >= 0) {
            collision_body_config_set(obj, 2, desc->anim, 1, 16, 0, 0, -17);
        }
    }
    return obj;
}

int stage_spawn_object_list(SpawnDesc *desc, short *count, int limit)
{
    FlashObject *obj;

    for (desc += *count; *count < limit; (*count)++, desc++) {
        obj = stage_spawn_object_from_desc(desc);
        if (obj == 0)
            return *count;
        if (desc->slot >= 0)
            stage_control.controllers[desc->slot] = obj;
    }
    return -1;
}

void stage_object_set_state(FlashObject *p, int state)
{
    p->state = state;
}

void stage_fill_pairs_until_done(int p, int values)
{
    mesh_stream_begin_edit(p, p);
    while (mesh_stream_next_record() == 0) {
        mesh_stream_write_uv_pair(values, values + 4);
        values += 8;
    }
}
