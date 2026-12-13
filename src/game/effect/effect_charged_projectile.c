/* @unit 0c12f828-0c12fa44 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct {
    char pad0[52];
    Ang3 rotation;
    char pad64[14101 - 64];
    signed char action;
} Owner;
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
    Owner *owner;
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


extern int actor_update_animation_flags(Owner *);
extern float math_cos_angle16(int), math_sin_angle16(int);
extern void object_destroy_and_unlink(Obj *);
typedef ModelPart PlayerModel;
typedef struct {
    PlayerModel *model;
    char pad4[0x3938 - 4];
} PlayerModelSlot;
extern PlayerModelSlot player_table_node12[];
extern void matrix_extract_origin_thunk(float *, Vec3 *);
void effect_tick_charged_projectile(Obj *e)
{

    if (e->owner->action != 26)
        e->phase = -1;
    switch (e->phase) {
    case 10:
        if ((signed char)actor_update_animation_flags(e->owner))
            return;
        e->scale.x += .05000000074505806f;
        e->scale.y += .05000000074505806f;
        e->scale.z += .05000000074505806f;
        if (--e->timer == 0)
            e->phase++;
        e->frame--;
        e->delay--;
        break;
    case 11:
        if ((signed char)actor_update_animation_flags(e->owner))
            return;
        e->scale.z += .06666667014360428f;
        if (--e->frame == 0)
            e->phase++;
        e->delay--;
        break;
    case 12:
        if ((signed char)actor_update_animation_flags(e->owner))
            return;
        if (--e->delay != 0)
            return;
        e->timer = 0;
        e->frame = 120;
        e->phase++;
        e->attachment = 0;
        e->rotation.x = e->owner->rotation.x;
        e->rotation.y = e->owner->rotation.y;
        e->rotation.z = e->owner->rotation.z;
        if (e->subphase == 0) {
            matrix_extract_origin_thunk(player_table_node12[e->id].model->transform, &e->position);
            e->rotation.x -= 12743;
        } else
            e->rotation.x -= 16384;
        break;
    case 13:
        e->velocity.x = math_cos_angle16(81920 - e->rotation.y) *
                        math_sin_angle16(81920 - e->rotation.x) * 80.0f;
        e->velocity.z = math_sin_angle16(81920 - e->rotation.y) *
                        math_sin_angle16(81920 - e->rotation.x) * 80.0f;
        e->velocity.y = -(math_cos_angle16(81920 - e->rotation.x) * 80.0f);
        e->position.x += e->velocity.x;
        e->position.z += e->velocity.z;
        e->position.y += e->velocity.y;
        if (--e->frame == 0)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
