/* @unit 0c0dbad4-0c0dbc28 @fill 00 */
#include "ps2_math.h"
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char phase, subphase;
    char pad16[6];
    short timer;
    char pad1e[10];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[0x132 - 0xae];
    signed char landed;
};
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short);
extern void round_request_push(Obj *, Vec3);
extern void item_spawn_rising_pickup(Obj *);
extern int common_model_bank;
extern signed char stage_area;
void effect_tick_delayed_stage_marker(Obj *);
void effect_spawn_delayed_stage_marker(Obj *owner, int variant)
{
    Obj *e;
    e = object_create_with_initializer(2, 0, model_bank_get_part_count(139, common_model_bank));
    if (e != 0) {
        e->callback = effect_tick_delayed_stage_marker;
        e->id = -1;
        e->variant = variant;
        e->rotation.x = (e->rotation.z = (e->rotation.y = 0));
        e->scale.x = (e->scale.z = (e->scale.y = 1.0f));
        model_bank_bind_object_parts(e, 139, common_model_bank);
        e->flags = 31;
        e->kind = 33;
    }
}

void effect_tick_delayed_stage_marker(Obj *e)
{
    if (stage_area != 2) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->timer = (e->variant != 0) ? (360) : (1);
        e->phase++;
    case 1:
        if ((--e->timer) == 0) {
            e->enabled = 1;
            collision_body_config_set(e, 2, 11, 1, 16, 0, -1, -17);
            e->landed = 0;
            e->phase++;
        }
        break;
    case 2:
        round_request_push(e, e->position);
        if (e->landed) {
            item_spawn_rising_pickup(e);
            e->phase++;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
