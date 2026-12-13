/* @unit 0c0d7f60-0c0d805c @fill 00 */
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
    char pad174[2];
    float opacity;
    char pad180[12];
    int count;
    Model *models[1];
    char pad200[100];
    short options, collision;
    char pad304[2];
    signed char field306;
    char pad307[45];
    float lifetime;
} Object;
extern signed char stage_area;
extern void object_destroy_and_unlink(Object *);
extern void stage_grid_fragments_spawn(Object *);
extern void audio_send_indexed_command_pair(int, void *);
void stage_grid_panel_break_respawn(Object *object)
{
    if (stage_area == 2) {
        object_destroy_and_unlink(object);
        return;
    }
    switch (object->state) {
    case 0:
        object->active = 1;
        object->mask = 15;
        object->collision = -1;
        object->options = -17;
        object->field306 = 0;
        object->timer = 3;
        object->lifetime = 150.0f;
        ++object->state;
        break;
    case 1:
        if (object->lifetime > 0.0f)
            break;
        object->active = 0;
        object->collision = 0;
        object->options = 0;
        stage_grid_fragments_spawn(object);
        audio_send_indexed_command_pair(64, 0);
        object->timer = 300;
        ++object->state;
        break;
    case 2:
        if (--object->timer == 0) {
            object->active = 1;
            object->mask = 1039;
            object->opacity = 0.0f;
            object->timer = 20;
            ++object->state;
        }
        break;
    default:
        object->opacity += 0.05f;
        if (--object->timer == 0) {
            object->mask = 15;
            object->state = 0;
        }
    }
}
