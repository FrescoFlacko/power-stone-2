/* @unit 0c15eb24-0c15eda8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, count, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, accel;
    char pad64[0xa8 - 0x64];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Rgba colour;
    int model_count;
    Model *models[16];
};
typedef struct {
    int sprite;
    short offset;
    char pad6[2];
    short delay;
    char pad10[2];
    int count;
    Vec3 position;
} ScreenBar;
extern int screen_bar_resource_bank;
#define resource_2 screen_bar_resource_bank
extern ScreenBar effect_screen_bar_defs[3];
extern Vec3 effect_screen_bar_scale;
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern float math_sin_angle16(int);
extern void object_destroy_and_unlink(Obj *);

/* Screen bar: opens to full width with a damped wobble, holds, collapses, then re-arms from its table entry. */
void effect_screen_bar_tick(Obj *e)
{
    float wave;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->enabled = 1;
    case 1:
        switch (e->subphase) {
        case 0:
            if (--e->timer <= 0) {
                e->subphase++;
                e->timer = 20;
                e->scale.y = 0.003125f;
            }
            break;
        case 1:
            e->timer--;
            wave = math_sin_angle16((int)((float)e->timer / 20.0f * 16384.0f)) * 1.0f;
            e->scale.x = (1.0f - wave) / 320.0f;
            if (e->timer <= 0) {
                e->subphase++;
                e->timer = 60;
                e->frame = 0;
            }
            break;
        case 2:
            e->timer--;
            e->frame++;
            wave = (float)e->timer / 60.0f * math_sin_angle16(e->frame << 13) * 0.2f;
            e->scale.x = (wave + 1.0f) / 320.0f;
            if (e->timer <= 0) {
                e->subphase++;
            }
            break;
        case 3:
            if (--e->count <= 0) {
                e->subphase++;
            }
            break;
        case 4:
            e->scale.x -= 0.0003125f;
            if (e->scale.x <= 0.0f) {
                e->timer = effect_screen_bar_defs[e->variant].delay + 390;
                e->count = effect_screen_bar_defs[e->variant].count;
                e->scale = effect_screen_bar_scale;
                e->phase++;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_screen_bars_create(int delay)
{
    int i, sprite;
    Obj *o;
    for (i = 0; i < 3; i++) {
        int setup;
        sprite = effect_screen_bar_defs[i].sprite;
        setup = model_bank_get_part_count(sprite, resource_2);
        if ((o = object_create_with_initializer(8, 0, setup)) != 0) {
            model_bank_bind_object_parts(o, sprite, resource_2);
            o->flags = 31;
            o->kind = 33;
            o->id = -1;
            o->callback = effect_screen_bar_tick;
            o->variant = i;
            o->timer = effect_screen_bar_defs[i].offset + effect_screen_bar_defs[i].delay + delay;
            o->count = effect_screen_bar_defs[i].count;
            o->position = effect_screen_bar_defs[i].position;
            o->scale = effect_screen_bar_scale;
        }
    }
}
