/* @unit 0c0db188-0c0db380 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Thrown stage debris: launch from the owner with the shared arc and spin, then burst into a random effect after 60 frames. */
typedef Vec3i Int3;
typedef ModelPart Model;
typedef struct Object Object;
struct Object {
    signed char active, id, kind;
    char pad3;
    void (*update)(Object *);
    char pad8[8];
    Object *owner;
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[10];
    Vec3 position;
    Int3 rotation;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[0xa8 - 0x64];
    signed char visible, mode;
    char padaa[2];
    short flags;
    char padae[22];
    Model *parts[2];
};
extern Vec3 stage_debris_arc_velocity[];
extern Vec3 stage_debris_arc_acceleration[];
extern Int3 stage_debris_arc_spin;
extern int stage_debris_arc_item_types[5];
extern int common_model_bank;
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Object *);
extern void effect_spawn_owner_sequence(Object *, int);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern int item_spawn_by_type(int, int, int, Vec3 *, int);
extern int rand(void);
void stage_debris_arc_tick(Object *e);

void stage_spawn_thrown_debris(Object *owner, int kind)
{
    Object *e;
    Model *part;
    if ((e = object_create_with_initializer(5, 0, 2)) != 0) {
        e->id = -1;
        e->update = stage_debris_arc_tick;
        e->owner = owner;
        e->kind = kind;
        e->flags = 15;
        e->mode = 1;
        e->position = owner->position;
        e->rotation.x = e->rotation.z = e->rotation.y = 0;
        part = e->parts[0];
        model_bank_bind_single_part(part, 6, 129, common_model_bank);
        part->active = 1;
        part->flags = 15;
        part = e->parts[1];
        model_bank_bind_single_part(part, 7, 129, common_model_bank);
        part->active = 1;
        part->flags = 15;
    }
}

void stage_debris_arc_tick(Object *e)
{
    switch (e->phase) {
    case 0:
        e->visible = 1;
        e->velocity = stage_debris_arc_velocity[0];
        e->acceleration = stage_debris_arc_acceleration[0];
        e->phase++;
    case 1:
        e->timer = 60;
        e->phase++;
    case 2:
        e->position.x += e->velocity.x;
        e->position.y += e->velocity.y;
        e->position.z += e->velocity.z;
        e->velocity.x += e->acceleration.x;
        e->velocity.y += e->acceleration.y;
        e->velocity.z += e->acceleration.z;
        e->rotation.x += stage_debris_arc_spin.x;
        e->rotation.y += stage_debris_arc_spin.y;
        e->rotation.z += stage_debris_arc_spin.z;
        if (--e->timer == 0) {
            effect_spawn_owner_sequence(e, 0);
            audio_send_indexed_command_pair(80, 0);
            item_spawn_by_type(stage_debris_arc_item_types[rand() % 5], 0, 0, &e->position, -1);
            e->phase++;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
