/* @unit 0c13c7c0-0c13cc84 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"
typedef struct Part {
    signed char flag;
    char pad1[5];
    short w6;
    char pad8[100];
    Vec3 position;
    char pad120[4];
    int spin;
    int turn;
    char pad132[12];
    Vec3 velocity;
    Ang3 drift;
} Part;
typedef ModelPart Model;
typedef struct {
    Model *model;
    char pad4[0x3938 - 4];
} PlayerModelSlot;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase, step;
    char pad23[4];
    signed char stage;
    short timer;
    char pad30[10];
    Vec3 origin;
    Vec3 position;
    Vec3 scale;
    char pad76[24];
    float transform[16];
    float *anchor;
    signed char visible, s169;
    char pad170[2];
    short fade;
    char pad174[18];
    int count;
    Part *parts[8];
};
extern int player_effect_model_banks[];
extern PlayerModelSlot player_table_node0[];
extern GameState game_state;
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(Part *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void vector3_add_in_place(void *, void *);
void effect_owner_anchored_model_tick(Obj *);
void effect_spawn_spin_scatter_parts(Obj *, signed char);
typedef struct {
    char pad0[14101];
    signed char action;
    char pad14102[0x3938 - 14102];
} Player;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern signed char stage_area;
extern Vec3 effect_spin_scatter_part_offsets[];
extern void matrix_extract_translation_vec3(float *, Vec3 *);
void effect_spin_scatter_parts_tick(Obj *e);

void effect_owner_anchored_model_tick(Obj *e)
{
    Player *pl = &player_table[e->id];
    if (game_state.stage == 1 && game_state.position_set == 2 &&
        e->stage != game_state.position_set) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        switch (e->subphase) {
        case 0:
            e->subphase++;
            e->step = 0;
            e->timer = 3;
        default:
            if (--e->timer <= 0) {
                e->phase++;
                e->visible = 1;
                e->timer = 25;
            }
            if (pl->action != 25)
                e->phase = 99;
        }
        break;
    case 1:
        if (pl->action != 25 || --e->timer <= 0)
            e->phase++;
        break;
    default:
        effect_spawn_spin_scatter_parts(e, 0);
        object_destroy_and_unlink(e);
        break;
    }
}


void effect_spawn_owner_anchored_model(Obj *p, signed char variant)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->id = p->id;
        o->callback = effect_owner_anchored_model_tick;
        o->variant = variant;
        o->position = *(Vec3 *)((char *)p + 52);
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->visible = 0;
        o->fade = 31;
        o->s169 = 33;
        model_bank_bind_part_origin(o->parts[0], 0, 7, player_effect_model_banks[o->id]);
        o->parts[0]->flag = 1;
        o->parts[0]->w6 = 15;
        o->owner = p;
        o->anchor = player_table_node0[o->id].model->transform;
        o->stage = game_state.position_set;
    }
}

void effect_spin_scatter_parts_tick(Obj *e)
{
    int i;
    unsigned int offset;
    Part *child;
    Vec3 delta;
    if (game_state.stage == 1 && game_state.position_set == 2 &&
        e->stage != game_state.position_set) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0: {
        unsigned int limit;
        int pull;
        e->phase++;
        e->timer = 60;
        offset = 0;
        limit = 2 * sizeof(Part *);
        pull = -1;
        for (;;) {
            child = *(Part **)((char *)&e->parts[0] + offset);
            child->velocity.z = 0.0f;
            child->velocity.x = 0.0f;
            child->velocity.y = 10.0f;
            child->drift.y = pull;
            offset += sizeof(Part *);
            if (offset >= limit)
                break;
        }
        for (i = 2; i < e->count; i++) {
            child = e->parts[i];
            child->velocity.x = math_sin_angle16((i - 2) * 10922) * 10.0f;
            child->velocity.z = math_cos_angle16((i - 2) * 10922) * 10.0f;
            child->velocity.y = 10.0f;
            child->drift.y = pull;
        }
    }
    case 1: {
        int step = 1820;
        for (i = 0; i < e->count; i++) {
            child = e->parts[i];
            vector3_add_in_place(&child->position, &child->velocity);
            delta.x = (float)child->drift.x;
            delta.y = (float)child->drift.y;
            delta.z = (float)child->drift.z;
            vector3_add_in_place(&child->velocity, &delta);
            child->spin += step;
        }
        if (e->timer <= 10)
            e->visible ^= 1;
        if (--e->timer <= 0)
            e->phase = 99;
        break;
    }
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_spawn_spin_scatter_parts(Obj *p, signed char variant)
{
    Obj *o;
    int i;
    int count = 8;
    if ((o = object_create_with_initializer(5, 1, count)) == 0)
        return;
    o->id = p->id;
    o->callback = effect_spin_scatter_parts_tick;
    o->variant = variant;
    o->position = p->position;
    matrix_extract_translation_vec3(p->transform, &o->origin);
    o->scale.x = o->scale.y = o->scale.z = 1.0f;
    o->visible = 1;
    o->fade = 31;
    o->s169 = 33;
    for (i = 0; i < 2; i++) {
        model_bank_bind_part_origin(o->parts[i], 1, 7, player_effect_model_banks[o->id]);
        o->parts[i]->flag = 1;
        o->parts[i]->w6 = 15;
        o->parts[i]->turn = i * 0x8000;
        vector3_add_in_place(&o->parts[i]->position, &effect_spin_scatter_part_offsets[i]);
    }
    for (i = 2; i < count; i++) {
        model_bank_bind_part_origin(o->parts[i], 2, 7, player_effect_model_banks[o->id]);
        o->parts[i]->flag = 1;
        o->parts[i]->w6 = 15;
        o->parts[i]->turn = i * 1820;
        vector3_add_in_place(&o->parts[i]->position, &effect_spin_scatter_part_offsets[i]);
    }
    o->owner = p;
    o->stage = stage_area;
}
