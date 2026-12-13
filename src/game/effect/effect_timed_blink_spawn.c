/* @unit 0c16c210-0c16c484 @fill EE @poolalign 4 -extra=a=400 */
#include "ps2_math.h"

typedef struct Model {
    char pad0[6];
    short kind;
    char pad8[32];
    Vec3 position;
    char pad52[52];
    Vec3 *anchor;
} Model;

typedef struct Effect {
    signed char pad0, player, subtype, pad3;
    void (*update)(struct Effect *);
    char pad8[12];
    signed char phase;
    char pad21[7];
    short timer;
    char pad30[10];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    Vec3 velocity;
    Vec3 acceleration;
    char pad100[68];
    signed char active, type;
    char pad170[2];
    short kind;
    char pad174[22];
    Model *models[3];
} Effect;

extern int model_bank_get_part_count(int, int);
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void effect_update_timed_blink_flight(Effect *);
extern void object_destroy_and_unlink(Effect *);
void effect_update_timed_blink_launcher(Effect *);
void effect_spawn_timed_blink_group(Effect *);
extern void actor_select_default_animation(Effect *, int);
extern void collision_body_config_set(Effect *, signed char, signed char, signed char, short, short,
                                      short, short);
extern int effect_model_bank, aux_model_bank;
extern struct AnimationRecord {
    char pad[15];
    signed char value;
} effect_timed_blink_anims[];

void effect_spawn_timed_blink_launcher(Effect *parent)
{
    Effect *p;

    model_bank_get_part_count(74, aux_model_bank);
    if ((p = object_create_with_initializer(5, 0, 1)) != 0) {
        p->update = effect_update_timed_blink_launcher;
        p->player = -1;
        p->subtype = 0;
        p->active = 1;
        p->kind = 31;
        p->type = 33;
        model_bank_bind_single_part(p->models[0], 0, 74, aux_model_bank);
        p->scale.x = p->scale.y = p->scale.z = 0.3f;
        p->position = parent->position;
        p->position.y += 50.0f;
    }
}

void effect_update_timed_blink_launcher(Effect *e)
{
    switch (e->phase) {
    case 0:
        effect_spawn_timed_blink_group(e);
        e->velocity.y = 0.0f;
        e->acceleration.y = 1.0f;
        e->timer = 180;
        e->phase++;
        break;
    case 1:
        e->position.y += e->velocity.y;
        e->velocity.y += e->acceleration.y;
        if (--e->timer == 0)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_spawn_timed_blink_group(Effect *parent)
{
    int i;
    Effect *p;

    for (i = 0; i < 7; i++) {
        model_bank_get_part_count(74, aux_model_bank);
        if ((p = object_create_with_initializer(1, 0, 3)) != 0) {
            p->update = effect_update_timed_blink_flight;
            p->player = -1;
            p->subtype = i;
            p->active = 1;
            p->kind = 31;
            p->type = 33;

            model_bank_bind_single_part(p->models[0], 0, 74, aux_model_bank);
            p->models[0]->kind = 15;
            model_bank_bind_single_part(p->models[1], 0, 84, effect_model_bank);
            p->models[1]->kind = 527;
            {
                Model **models = p->models;
                models[1]->anchor = &models[0]->position;
            }
            model_bank_bind_single_part(p->models[2], 1, 84, effect_model_bank);
            p->models[2]->kind = 15;
            {
                Model **models = p->models;
                models[2]->anchor = &models[0]->position;
            }

            p->scale.x = p->scale.y = p->scale.z = 0.7f;
            p->position = parent->position;
            actor_select_default_animation(p, effect_timed_blink_anims[0].value);
            collision_body_config_set(p, 3, 6, 0, 256, 15, 15, -16);
        }
    }
}
