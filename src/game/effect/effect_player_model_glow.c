/* @unit 0c1416f8-0c14188a @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct Object {
    signed char pad0, kind, variant, pad3;
    void (*update)(struct Object *);
    char pad8[8];
    struct Object *owner;
    signed char state, substate;
    char pad22[18];
    Vec3 pos;
    char pad34[0xa8 - 0x34];
    signed char active, mode;
    short pad170, flags;
    char pad174[2];
    float fade;
    Vec3 glow;
    char pad192[4];
    Model *models[16];
} Object;
typedef struct {
    Object *models[16];
    char pad64[0x3938 - 64];
} PlayerSlot;
extern PlayerSlot player_table_node0[];
extern int player_effect_model_banks[];
extern int effect_player_model_glow_models[];
Object *object_create_with_initializer(int, int, int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(Object *, int, int);
void object_destroy_and_unlink(Object *);
void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
void effect_tick_player_model_glow(Object *);
void effect_spawn_player_model_glow(Object *owner, int variant)
{
    Object *o;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(1, player_effect_model_banks[owner->kind]))) != 0) {
        model_bank_bind_object_parts(o, 1, player_effect_model_banks[owner->kind]);
        o->flags = 1057;
        o->mode = owner->mode;
        o->models[0]->flags = 31;
        o->models[0]->scale.x = o->models[0]->scale.y = o->models[0]->scale.z = 1.0f;
        o->glow.x = o->glow.y = o->glow.z = 1.0f;
        o->update = effect_tick_player_model_glow;
        o->kind = owner->kind;
        o->variant = (signed char)variant;
        matrix_extract_origin_thunk(
            &player_table_node0[owner->kind].models[effect_player_model_glow_models[variant]]->pos,
            &o->pos);
    }
}
void effect_tick_player_model_glow(Object *p)
{
    switch (p->state) {
    case 0:
        ++p->state;
        p->substate = 0;
        p->active = 1;
    case 1:
        matrix_extract_origin_thunk(
            &player_table_node0[p->kind].models[effect_player_model_glow_models[p->variant]]->pos,
            &p->pos);
        p->models[0]->rotation.z += 1092;
        p->models[0]->scale.x += 0.1f;
        p->models[0]->scale.z = p->models[0]->scale.y = p->models[0]->scale.x;
        p->glow.x -= 0.1f;
        p->glow.y = p->glow.z = p->glow.x;
        if (!(p->fade > 0.0f))
            object_destroy_and_unlink(p);
        break;
    }
}
