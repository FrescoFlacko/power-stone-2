/* @unit 0c13fc40-0c13ff3c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Rgba Color;
typedef struct {
    signed char active, id;
    char pad2[38];
    Vec3 position;
    Ang3 rotation;
    char pad64[14101 - 64];
    signed char action;
} Player;
typedef ModelPartMotion Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Player *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    Model *models[16];
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};


extern int player_effect_model_banks[];
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern void model_bank_bind_object_parts(Obj *, int, int), player_voice_play(Player *, int),
    effect_spawn_rising_aura_pulse(Obj *, int), object_destroy_and_unlink(Obj *);
void effect_tick_owner_rising_aura(Obj *);
void effect_spawn_owner_rising_aura(Player *owner, signed char variant);

void effect_spawn_owner_rising_aura(Player *owner, signed char variant)
{
    Obj *e;
    int count = model_bank_get_part_count(11, player_effect_model_banks[owner->id]);
    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        e->id = -1;
        e->variant = variant;
        e->head.callback = effect_tick_owner_rising_aura;
        e->owner = owner;
        model_bank_bind_object_parts(e, 11, player_effect_model_banks[owner->id]);
        e->enabled = 0;
        e->flags = 15;
        e->kind = 33;
        e->rotation = owner->rotation;
        e->position = owner->position;
    }
}
void effect_tick_owner_rising_aura(Obj *e)
{
    e->rotation.y += 182;
    e->position.x = e->owner->position.x;
    e->position.y = e->owner->position.y + e->velocity.y;
    e->position.z = e->owner->position.z;
    if (e->owner->action != 26) {
        player_voice_play(e->owner, 33);
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        player_voice_play(e->owner, 32);
        e->enabled = 1;
        e->models[0]->active = 1;
        e->models[1]->active = 0;
        e->models[2]->active = 0;
        e->velocity.y = 150.0f;
        e->timer = 60;
        ++e->phase;
        /* fall through */
    case 1:
        e->velocity.y += 5.0f;
        if (--e->timer == 0) {
            e->timer = 30;
            e->frame = 0;
            ++e->phase;
        }
        break;
    case 2:
        if (e->frame++ % 30 == 0)
            effect_spawn_rising_aura_pulse(e, 0);
        if (--e->timer == 0) {
            e->models[1]->active = 1;
            e->models[1]->flags = 1039;
            e->models[1]->color.alpha = 0.0f;
            e->models[2]->active = 1;
            e->models[2]->flags = 1039;
            e->models[2]->color.alpha = 0.0f;
            e->timer = 30;
            ++e->phase;
        }
        break;
    case 3:
        e->models[1]->color.alpha += 1.0f / 30.0f;
        e->models[2]->color.alpha += 1.0f / 30.0f;
        if (e->frame++ % 30 == 0)
            effect_spawn_rising_aura_pulse(e, 0);
        if (--e->timer == 0) {
            e->timer = 120;
            ++e->phase;
        }
        break;
    case 4:
        if (e->frame++ % 30 == 0)
            effect_spawn_rising_aura_pulse(e, 0);
        if (--e->timer == 0) {
            e->models[0]->flags = 1039;
            e->models[0]->color.alpha = 1.0f;
            e->timer = 30;
            ++e->phase;
        }
        break;
    case 5:
        e->models[0]->color.alpha -= 1.0f / 30.0f;
        e->models[1]->color.alpha -= 1.0f / 30.0f;
        e->models[2]->color.alpha -= 1.0f / 30.0f;
        if (--e->timer == 0) {
            ++e->phase;
        }
        break;
    default:
        player_voice_play(e->owner, 33);
        object_destroy_and_unlink(e);
        break;
    }
}
