/* @unit 0c15d5b4-0c15d61c @fill 00 */
#include "ps2_math.h"
typedef struct {
    char pad0[20];
    signed char state;
    char pad15[7];
    short timer;
    char pad1e[10];
    Vec3 position;
    char pad34[4];
    int clock;
    char pad3c[16];
    Vec3 mid;
    Vec3 next;
} Mover;
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void object_destroy_and_unlink(Mover *);

void motion_vector_state_countdown(Mover *mover)
{
    mover->clock += 1820;
    switch (mover->state) {
    case 0:
        vector3_add_in_place(&mover->position, &mover->mid);
        vector3_add_in_place(&mover->mid, &mover->next);
        if (--mover->timer == 0)
            mover->state++;
        break;
    case 1:
        object_destroy_and_unlink(mover);
        break;
    }
}
