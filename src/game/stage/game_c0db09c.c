/* @unit 0c0db09c-0c0db188 @fill 00 */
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
void stage_slot_claim_platform_slide(Object *object)
{
    if (stage_area != 2) {
        object_destroy_and_unlink(object);
        return;
    }
    switch (object->state) {
    case 0:
        object->active = 1;
        object->state++;
    case 1:
        if (stage_slot_is_claimed(object->kind)) {
            audio_send_indexed_command_pair(70, 0);
            object->timer = 20;
            object->state++;
        }
        break;
    case 2:
        if (object->kind == 7)
            object->position.z += 5.0f;
        if (--object->timer == 0) {
            object->timer = 30;
            object->state++;
        }
        break;
    case 3:
        if (--object->timer == 0) {
            audio_send_indexed_command_pair(70, 0);
            object->timer = 20;
            object->state++;
        }
        break;
    case 4:
        if (object->kind == 7)
            object->position.z += -5.0f;
        if (--object->timer == 0) {
            stage_slot_release_claim(object->kind);
            object->state = 1;
        }
        break;
    }
}
