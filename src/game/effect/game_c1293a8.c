/* @unit 0c1293a8-0c129534 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Ang3 Angles;

typedef ModelPart Model;

typedef struct Object {
    char field00;
    signed char id;
    char pad02[2];
    void (*update)(struct Object *);
    char pad08[8];
    struct Object *owner;
    signed char state;
    char pad15[7];
    short timer;
    char pad1e[10];
    Vec3 position;
    Angles rotation;
    char pad40[0xa8 - 0x40];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Model *models[1];
} Object;

extern int player_effect_model_banks[];
extern int rand(void), model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern void object_destroy_and_unlink(Object *);
void effect_tick_owner_flash_model(Object *);

/* manual: Allocate the attached glow, choose its random heading, and copy its owner position. */
void effect_spawn_owner_flash_model(Object *owner)
{
    Object *e;
    int count = model_bank_get_part_count(8, player_effect_model_banks[owner->id]);
    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        e->update = effect_tick_owner_flash_model;
        e->id = -1;
        e->owner = owner;
        model_bank_bind_object_parts(e, 8, player_effect_model_banks[owner->id]);
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        e->rotation.x = 0;
        e->rotation.y = (rand() % 16) << 12;
        e->rotation.z = 0;
        e->position = owner->position;
    }
}

/* manual: Fade the model in, hold it, fade it out, then release the effect. */
void effect_tick_owner_flash_model(Object *e)
{
    switch (e->state) {
    case 0:
        e->models[0]->active = 1;
        e->models[0]->flags = 543;
        e->models[0]->red = 0.0f;
        e->models[0]->green = 0.0f;
        e->models[0]->blue = 0.0f;
        e->timer = 10;
        ++e->state;
        /* fall through */
    case 1:
        e->models[0]->red += 0.1f;
        e->models[0]->green += 0.1f;
        e->models[0]->blue += 0.1f;
        if (--e->timer == 0) {
            e->timer = 10;
            ++e->state;
        }
        break;
    case 2:
        if (--e->timer == 0) {
            e->timer = 10;
            ++e->state;
        }
        break;
    case 3:
        e->models[0]->red -= 0.1f;
        e->models[0]->green -= 0.1f;
        e->models[0]->blue -= 0.1f;
        if (--e->timer == 0)
            ++e->state;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
