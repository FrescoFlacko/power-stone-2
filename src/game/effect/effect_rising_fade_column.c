/* @unit 0c0ec1e4-0c0ec3ac @fill 00 */
#include "ps2_math.h"
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char phase, subphase;
    char pad22[5];
    signed char anchor_id;
    short timer;
    char pad30[10];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad76[88];
    int anchor;
    signed char visible, s169;
    char pad170[2];
    short fade;
    char pad174[6];
    Vec3 color;
};
extern signed char stage_control_subphase;
extern int stage_anchor_objects[];
extern int common_model_bank;
extern int rand(void);
extern void object_destroy_and_unlink(Obj *);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern Obj *object_create_with_initializer(int, int, int);
void effect_rising_fade_column_spawn(signed char variant);

void effect_rising_fade_column_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 0;
        e->fade = 17;
        e->fade |= 0x200;
        e->color.x = e->color.y = e->color.z = 1.0f;
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        e->timer = rand() % 256;
    case 1:
        if (--e->timer <= 0) {
            e->phase++;
            e->visible = 1;
            e->timer = 180;
        }
        break;
    case 2:
        if (--e->timer <= 0) {
            e->phase++;
        } else {
            e->scale.y += 0.05f;
            e->position.y += 10.0f;
            e->color.x -= 0.0055555557f;
            e->color.y -= 0.0055555557f;
            e->color.z -= 0.0055555557f;
            if (e->color.x < 0.0f)
                e->color.x = 0.0f;
            if (e->color.y < 0.0f)
                e->color.y = 0.0f;
            if (e->color.z < 0.0f)
                e->color.z = 0.0f;
        }
        if (stage_control_subphase >= 12 && stage_control_subphase <= 14)
            e->phase = 99;
        break;
    case 3:
        effect_rising_fade_column_spawn(e->variant);
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_rising_fade_column_spawn(signed char variant)
{
    Obj *o;
    int model;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(model = variant + 163, common_model_bank))) != 0) {
        model_bank_bind_object_parts(o, model, common_model_bank);
        o->callback = effect_rising_fade_column_tick;
        o->id = -1;
        o->fade = 31;
        o->s169 = 33;
        o->variant = variant;
    }
}
