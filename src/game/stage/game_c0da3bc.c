/* @unit 0c0da3bc-0c0da4fc @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Vec3i Int3;
typedef ModelPart Model;
typedef struct Object {
    signed char flags, id, kind;
    char pad3[17];
    signed char state, substate;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    Int3 rotation;
    Vec3 scale, velocity, acceleration;
    char pad100[68];
    signed char active, attribute, field170, field171;
    short mask;
    char pad174[18];
    int count;
    Model *models[1];
} Object;

extern signed char stage_area;
extern void object_destroy_and_unlink(Object *);
extern int stage_slot_is_claimed(int);
extern void audio_send_indexed_command_pair(int, void *);
extern void stage_slot_release_claim(int);
void stage_slot_claim_launch_arc(Object *e)
{
    if (stage_area != 2) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->state) {
    case 0:
        e->velocity.z = e->position.x;
        e->acceleration.z = e->position.y;
        e->active = 1;
        ++e->state;
    case 1:
        if (stage_slot_is_claimed(e->kind)) {
            audio_send_indexed_command_pair(79, 0);
            e->position.x = e->velocity.z;
            e->position.y = e->acceleration.z;
            e->velocity.x = 10.0f;
            e->acceleration.x = -0.0f;
            e->velocity.y = 25.0f;
            e->acceleration.y = -1.0f;
            e->timer = 50;
            ++e->state;
        }
        break;
    case 2:
        e->models[0]->rotation.z += -1274;
        e->position.x += e->velocity.x;
        e->velocity.x += e->acceleration.x;
        e->position.y += e->velocity.y;
        e->velocity.y += e->acceleration.y;
        if (--e->timer == 0) {
            e->position.x = e->velocity.z;
            e->position.y = e->acceleration.z;
            e->models[0]->rotation.z = 0;
            stage_slot_release_claim(e->kind);
            e->state = 1;
        }
    }
}
