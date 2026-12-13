/* @unit 0c16f14c-0c16f210 @fill 00 */
#include "ps2_math.h"
typedef struct Part {
    char pad0[24];
    float scale;
    float yaw;
    float pitch;
} Part;
typedef struct Actor {
    char pad0[20];
    signed char phase;
    char pad21[7];
    short timer;
    char pad30[10];
    Vec3 position;
    Vec3 rotation;
    float sx, sy, sz;
    Vec3 aim;
    char pad58[80];
    signed char visible;
    char pad169[11];
    float spread;
    char padb8[8];
    int count;
    Part *parts[1];
    char padc8[828];
    int link;
} Actor;
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void object_destroy_and_unlink(Actor *);

void actor_part_shrink_blink_tick(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        vector3_add_in_place(&actor->position, &actor->aim);
        if (actor->link != 0) {
            actor->timer = 10;
            actor->phase++;
        } else {
            if (actor->timer < 5) {
                Part *aimed;
                actor->parts[0]->scale *= 0.8f;
                aimed = actor->parts[0];
                aimed->yaw = aimed->pitch = actor->spread;
            }
            if (--actor->timer > 0)
                return;
            actor->phase = 2;
        }
        break;
    case 1:
        actor->visible = actor->timer % 2;
        if (--actor->timer > 0)
            return;
        actor->phase++;
        break;
    case 2:
        object_destroy_and_unlink(actor);
        break;
    }
}
