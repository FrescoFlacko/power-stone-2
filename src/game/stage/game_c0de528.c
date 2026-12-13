/* @unit 0c0de528-0c0de650 @fill 00 */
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

extern void object_destroy_and_unlink(Object *);
extern void actor_build_axis_flags(short *, Int3 *);
extern int collision_body_rising(Object *);
extern void camera_all_slots_start_shake(int, int, int, int, int);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void effects_spawn_configured_burst(Vec3 *, int, int, int);
extern signed char stage_area;
extern float stage_fall_out_y;
void stage_falling_rock_impact_tick(Object *object)
{
    int i;
    Model *child;
    if (stage_area) {
        object_destroy_and_unlink(object);
        return;
    }
    switch (object->state) {
    case 0:
        object->state++;
        object->substate = 0;
        object->active = 1;
        object->models[0]->position.y -= 30.0f;
        object->field170 = 1;
        object->field171 = 5;
        actor_build_axis_flags(&object->mask, &object->rotation);
        for (i = 0; i < object->count; i++) {
            child = object->models[i];
            actor_build_axis_flags(&child->flags, &child->rotation);
        }
    case 1:
        object->position.y -= 20.0f;
        if (collision_body_rising(object)) {
            camera_all_slots_start_shake(2, 20, 256, 30, 0);
            audio_send_indexed_command_pair(65, &object->position);
            effects_spawn_configured_burst(&object->position, 0, 0, 0);
            object_destroy_and_unlink(object);
        } else if (object->position.y < stage_fall_out_y)
            object_destroy_and_unlink(object);
    }
}
