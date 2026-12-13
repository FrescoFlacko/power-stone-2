/* @unit 0c0de650-0c0de728 @fill 00 */
#include "ps2_math.h"
typedef struct Part {
    unsigned char visible;
    char pad01[5];
    short flags;
    char pad08[0x68 - 8];
    Vec3 *anchor;
    Vec3 position;
} Part;
typedef struct Object Object;
struct Object {
    signed char kind, player, variant, slot;
    void (*update)(Object *);
    char pad08[8];
    Object *owner;
    signed char phase;
    char pad15[2];
    signed char state;
    char pad18[4];
    short timer, frame;
    char pad20[4];
    short angle;
    char pad26[2];
    Vec3 position;
    int pitch, heading, roll;
    Vec3 scale, velocity, acceleration;
    char pad64[0xa8 - 0x64];
    unsigned char visible, mode;
    char padaa[2];
    unsigned short flags;
    char padae[0xc4 - 0xae];
    Part *parts[214];
    short owner_angle;
    char pad41e[0x3715 - 0x41e];
    signed char action;
};
extern int model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern int common_model_bank;
extern int model_bank_bind_object_parts(Object *, int, int);
extern void actor_select_stage_animation(Object *, int);
extern void collision_body_config_set(Object *, int, int, int, int, int, int, int);
extern void stage_falling_rock_impact_tick(Object *);

void stage_spawn_slot_offset_effect(Vec3 *position, int slot)
{
    Object *e;
    if ((e = object_create_with_initializer(
             1, 0, model_bank_get_part_count(20, common_model_bank))) != 0) {
        model_bank_bind_object_parts(e, 20, common_model_bank);
        e->update = stage_falling_rock_impact_tick;
        e->player = -1;
        e->slot = slot;
        e->flags = 15;
        e->mode = 33;
        actor_select_stage_animation(e, 5);
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        collision_body_config_set(e, 2, 12, 0, 256, 15, 0, -1);
        e->position = *position;
        e->position.y += 20.0f * (float)(15 * slot + 120);
    }
}
