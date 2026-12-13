/* @unit 0c0eaf38-0c0eb110 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Stage debris pieces (eight variants): launched by variant, they integrate and spin by variant, blink in their
   last 45 frames and expire after 90; the spawner creates the variant's part. */
typedef struct Obj Obj;
struct Obj {
    signed char active, player, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[20 - 8];
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[10];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale, velocity, acceleration;
    char pad64[0xa8 - 0x64];
    signed char visible, layer;
    char padaa[2];
    short flags;
};
extern int common_model_bank;
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);

void stage_update_debris_piece(Obj *o)
{
    switch (o->phase) {
    case 0:
        o->phase++;
        o->visible = 1;
        o->timer = 90;
        switch (o->variant) {
        case 0:
            o->velocity.x = 2.0f;
            o->velocity.z = 2.0f;
            o->velocity.y = 15.0f;
            o->acceleration.y = -1.0f;
            break;
        case 1:
            o->velocity.x = 2.0f;
            o->velocity.z = -2.0f;
            o->velocity.y = 15.0f;
            o->acceleration.y = -1.0f;
            break;
        case 2:
            o->velocity.x = 2.0f;
            o->velocity.y = 2.0f;
            o->velocity.y = 15.0f;
            o->acceleration.y = -1.0f;
            break;
        case 4:
        case 5:
            o->velocity.x = 2.0f;
            break;
        case 3:
        case 6:
        case 7:
            o->velocity.x = 1.0f;
            break;
        }
        /* fall through */
    case 1:
        switch (o->variant) {
        case 0:
        case 1:
        case 2:
            o->rotation.z -= 182;
            o->scale.x += 0.01f;
            o->scale.y += 0.01f;
            o->scale.z += 0.01f;
            break;
        case 4:
        case 5:
            o->rotation.z -= 1092;
            break;
        case 3:
        case 6:
        case 7:
            if (o->rotation.z >= -16384)
                o->rotation.z -= 182;
            else
                o->rotation.z = -16384;
            break;
        }
        vector3_add_in_place(&o->position, &o->velocity);
        vector3_add_in_place(&o->velocity, &o->acceleration);
        if (o->timer <= 45)
            o->visible ^= 1;
        if (--o->timer <= 0)
            o->phase++;
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void *stage_spawn_debris_piece(int source, int variant)
{
    Obj *o;
    int part;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(part = variant + 176, common_model_bank))) != 0) {
        model_bank_bind_object_parts(o, part, common_model_bank);
        o->callback = stage_update_debris_piece;
        o->player = -1;
        o->flags = 15;
        o->layer = 33;
        o->variant = variant;
    }
    return o;
}
