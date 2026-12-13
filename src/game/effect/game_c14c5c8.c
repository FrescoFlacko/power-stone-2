/* @unit 0c14c5c8-0c14c7a0 @fill 00 */
#include "ps2_math.h"
#include "ps2_effect.h"
typedef Ang3 Angles;
typedef EffectModel Model;
typedef struct Object Object;
struct Object {
    char first;
    signed char id, subtype;
    char pad0;
    void (*update)(Object *);
    char pad1[8];
    Object *parent;
    signed char state, substate;
    char pad2[6];
    short timer;
    char pad3[10];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
    char pad4[88];
    void *link;
    signed char visible, kind;
    short pad5;
    short flags;
    char pad6[22];
    Model *models[16];
};
typedef struct {
    int value, other;
} Resource;
extern Resource player_model_banks_b[];
extern Vec3 effect_orb_impact_burst_zero_scale;
Object *object_create_with_initializer(int, int, int);
int model_bank_bind_single_part(Model *, int, int, int);
void actor_select_player_animation(Object *, int);
void collision_body_config_set(Object *, int, int, int, int, int, int, int);
void effect_spawn_random_drifter(Object *, Vec3 *);
void object_destroy_and_unlink(Object *);
void effect_tick_orb_impact_burst(Object *);
void effect_spawn_orb_impact_burst(Object *src)
{
    Object *e;
    if ((e = object_create_with_initializer(1, 0, 2)) == 0)
        return;
    model_bank_bind_single_part(e->models[0], 9, 10, player_model_banks_b[src->id].value);
    model_bank_bind_single_part(e->models[1], 9, 10, player_model_banks_b[src->id].value);
    e->update = effect_tick_orb_impact_burst;
    e->id = src->id;
    e->subtype = src->subtype;
    e->visible = 1;
    e->flags = 31;
    e->kind = 33;
    e->parent = src;
    e->link = 0;
    e->position = src->position;
    e->position.y -= 110.6f;
    actor_select_player_animation(e, 7);
    e->scale = effect_orb_impact_burst_zero_scale;
    collision_body_config_set(e, 1, 36, 0, 256, ~(1 << e->id), 0, -16);
}
void effect_tick_orb_impact_burst(Object *e)
{
    switch (e->state) {
    case 0:
        ++e->state;
        e->substate = 0;
    case 1:
        e->models[0]->rotation.y += 1456;
        e->models[1]->rotation.y -= 1456;
        switch (e->substate) {
        case 0:
            e->timer = 10;
            ++e->substate;
        case 1:
            effect_spawn_random_drifter(e, &e->position);
            e->scale.x += 0.15f;
            e->scale.y = e->scale.z = e->scale.x;
            if (--e->timer <= 0) {
                e->timer = 5;
                ++e->substate;
            }
            break;
        default:
            e->scale.x += 0.15f;
            e->scale.z += 0.15f;
            e->scale.y -= 0.3f;
            if (!(e->scale.y > 0.0f))
                object_destroy_and_unlink(e);
            break;
        }
        break;
    }
}
