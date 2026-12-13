/* @unit 0c13e518-0c13e620 @fill 00 */
#include "ps2_math.h"
#include "ps2_actor.h"
typedef struct Object {
    signed char kind, player, mode, pad3;
    void *callback;
    char pad8[8];
    struct Object *owner;
    signed char state, phase;
    char pad22[6];
    short timer, timer2;
    char pad32[8];
    Vec3 position;
    int rotationX, rotationY, rotationZ;
    Vec3 scale;
} Object;
typedef struct {
    char pad[14101];
    signed char action;
    char tail[546];
} Player;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table)
extern void object_destroy_and_unlink(Object *);
void effect_owner_squash_pulse_tick(Object *p)
{
    Player *pl = &player_table[p->player];
    switch (p->state) {
    case 0:
        ++p->state;
        p->timer = 180;
        p->timer2 = 60;
    case 1:
        p->rotationY += 1820;
        if (pl->action != 26 || --p->timer <= 0)
            ++p->state;
        switch (p->phase) {
        case 0:
            p->scale.x += 0.01f;
            if (p->scale.x >= 1.2f) {
                p->scale.x = 1.2f;
                ++p->phase;
            }
            p->scale.z = p->scale.x;
            if (p->scale.y >= 0.8f)
                p->scale.y -= 0.01f;
            break;
        case 1:
            p->scale.x -= 0.01f;
            if (p->scale.x <= 0.8f) {
                p->scale.x = 0.8f;
                p->phase = 0;
            }
            p->scale.z = p->scale.x;
            if (p->scale.y <= 1.2f)
                p->scale.y += 0.01f;
            break;
        }
        p->position = p->owner->position;
        break;
    default:
        object_destroy_and_unlink(p);
    }
}
