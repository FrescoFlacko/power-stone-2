/* @unit 0c0dc2d0-0c0dc548 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Twin stage shards: fly apart from the owner with per-shard arcs and spin, flash, then fade away. */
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
    char padae[2];
    float alpha;
    char padb4[16];
    Model *model;
};
extern Vec3 stage_shard_fly_velocities[];
extern Vec3 stage_shard_fly_acceleration[];
extern Int3 stage_shard_spin_rates[];
extern int common_model_bank;
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Object *);
void stage_shard_fly_fade_tick(Object *e);

void stage_spawn_twin_shards(Object *owner, int resource)
{
    Object *e;
    Model *part;
    int i;
    for (i = 0; i < 2; i++) {
        if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
            e->id = -1;
            e->update = stage_shard_fly_fade_tick;
            e->owner = owner;
            e->kind = i;
            e->flags = 15;
            e->mode = 1;
            e->position = owner->position;
            e->rotation.x = e->rotation.z = e->rotation.y = 0;
            part = e->model;
            model_bank_bind_single_part(part, i, resource, common_model_bank);
            part->active = 1;
            part->flags = 15;
        }
    }
}

void stage_shard_fly_fade_tick(Object *e)
{
    Model *part;
    switch (e->phase) {
    case 0:
        e->visible = 1;
        e->velocity = stage_shard_fly_velocities[e->kind];
        e->acceleration = stage_shard_fly_acceleration[0];
        e->phase++;
    case 1:
        e->timer = 40;
        e->phase++;
    case 2:
        e->position.x += e->velocity.x;
        e->velocity.x += e->acceleration.x;
        e->position.y += e->velocity.y;
        e->velocity.y += e->acceleration.y;
        part = e->model;
        part->rotation.x += stage_shard_spin_rates[e->kind].x;
        part->rotation.y += stage_shard_spin_rates[e->kind].y;
        part->rotation.z += stage_shard_spin_rates[e->kind].z;
        if (--e->timer == 0) {
            e->flags = 1039;
            e->alpha = 1.0f;
            e->timer = 20;
            e->phase++;
        }
        break;
    default:
        e->position.x += e->velocity.x;
        e->velocity.x += e->acceleration.x;
        e->position.y += e->velocity.y;
        e->velocity.y += e->acceleration.y;
        part = e->model;
        part->rotation.x += stage_shard_spin_rates[e->kind].x;
        part->rotation.y += stage_shard_spin_rates[e->kind].y;
        part->rotation.z += stage_shard_spin_rates[e->kind].z;
        e->alpha -= 0.05f;
        if (--e->timer == 0)
            object_destroy_and_unlink(e);
    }
}
