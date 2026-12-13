/* @unit 0c0f6b1c-0c0f6cac @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_effect.h"

#define BYTE(p, o) (*(signed char *)((char *)(p) + (o)))
extern char *object_create_with_initializer(int, int, int);
extern void collision_body_config_set(void *, int, int, int, int, int, int, int);
extern int model_bank_bind_part_origin(void *, int, int, int);
extern void effect_multipart_flash_update(void *);
extern int effect_model_bank;

void *stage_spawn_elevated_effect(int variant, int angle, EffectVector *position)
{
    int count = 6;
    char *object;
    EffectObject *e;
    int i;
    if ((e = (EffectObject *)object_create_with_initializer(2, 0, count)) != 0) {
        object = (char *)e;
        e->callback = (int)effect_multipart_flash_update;
        e->player = -1;
        e->flags = 15;
        e->priority = 33;
        e->kind = variant;
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        collision_body_config_set(object, 3, 28, 1, 64, 0, 0, 16);
        for (i = 0; i < count; ++i) {
            e->part[i]->flags = 31;
            e->part[i]->active = 0;
            e->part[i]->flags |= 512;
            e->part[i]->color.rgba.red = e->part[i]->color.rgba.green =
                e->part[i]->color.rgba.blue = 1.0f;
        }
        model_bank_bind_part_origin(e->part[0], 0, 44, effect_model_bank);
        model_bank_bind_part_origin(e->part[1], 1, 44, effect_model_bank);
        model_bank_bind_part_origin(e->part[2], 11 + variant, 44, effect_model_bank);
        model_bank_bind_part_origin(e->part[3], 3, 44, effect_model_bank);
        model_bank_bind_part_origin(e->part[4], 4 + variant, 44, effect_model_bank);
        model_bank_bind_part_origin(e->part[5], 2, 44, effect_model_bank);
        e->part[4]->scale.x = e->part[4]->scale.y = e->part[4]->scale.z = 1.05f;
        BYTE(object, 170) = 1;
        BYTE(object, 171) = 4;
        e->position = *position;
        e->position.y += 240.0f;
        e->rotation_y = angle;
    }
    return e;
}
