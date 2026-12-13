/* @unit 0c0dd674-0c0dd728 @fill 00 */
#include "ps2_math.h"
typedef struct {
    signed char active;
    char pad1[5];
    short transform[3];
    char padc[0x78 - 12];
    Vec3i position;
} Child;
typedef struct {
    signed char kind, player, type;
    char pad3[17];
    signed char phase;
    char pad15[0x28 - 21];
    Vec3i position, rotation;
    char pad40[0xa8 - 0x40];
    signed char visible;
    char pada9[3];
    short transform[3];
    char padb2[14];
    int count;
    Child *children[1];
} Actor;
extern Vec3i stage_static_prop_positions[];
int object_destroy_and_unlink(Actor *);
void actor_build_axis_flags(short *, Vec3i *);
extern signed char stage_area;
int stage_static_prop_place_tick(Actor *actor, int a5, int a6, int a7)
{
    int i;
    if (stage_area)
        return object_destroy_and_unlink(actor);
    switch (actor->phase) {
    case 0:
        actor->phase++;
        actor->visible = 1;
        actor->position = stage_static_prop_positions[actor->type];
        actor_build_axis_flags(actor->transform, &actor->rotation);
        for (i = 0; i < actor->count; i++) {
            Child *child = actor->children[i];
            actor_build_axis_flags(child->transform, &child->position);
        }
        break;
    case 1:
        break;
    }
}
