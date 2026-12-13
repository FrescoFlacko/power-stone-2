/* @unit 0c0f4aac-0c0f4b68 @fill EE */
#include "ps2_math.h"
extern float effect_debris_gravity[];
typedef Vec3 DebrisVector;
typedef struct {
    char pad0[20];
    signed char phase, spin;
    char pad16[6];
    short timer;
    char pad1e[10];
    DebrisVector position;
    int angle[3];
    char pad40[12];
    DebrisVector velocity;
    char pad58[0xa8 - 0x58];
    signed char active;
} Debris;
int object_destroy_and_unlink(Debris *);
float vector3_add(DebrisVector *, DebrisVector *, DebrisVector *);

int effect_debris_update(Debris *effect)
{
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->spin = 0;
        effect->active = 1;
        effect->timer = 20;
        /* Fall through: integrate velocity on the initialization frame too. */
    case 1:
        effect->velocity.y += *(effect_debris_gravity);
        vector3_add(&effect->position, &effect->position, &effect->velocity);
        switch (effect->spin) {
        case 0:
            --effect->timer;
            if (effect->timer <= 0) {
                ++effect->spin;
                effect->timer = 40;
            }
            break;
        case 1:
            effect->angle[0] += 1456;
            effect->angle[1] += 1092;
            effect->angle[2] += 1820;
            --effect->timer;
            if (effect->timer <= 0)
                return object_destroy_and_unlink(effect);
            break;
        }
        break;
    }
}
