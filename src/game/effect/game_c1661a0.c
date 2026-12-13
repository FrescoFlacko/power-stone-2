/* @unit 0c1661a0-0c166270 @fill 00 */
#include "ps2_actor.h"
#include "ps2_math.h"
typedef struct Object {
    char flags;
    signed char player;
    char pad[18];
    signed char state;
    char pad2[7];
    short angle;
    char pad3[34];
    Vec3 scale;
} Object;
extern PlayerMotionColumn player_table_aura_action[];
extern void object_destroy_and_unlink(Object *);
extern float math_sin_angle16(int);
void effect_owner_aura_pulse_tick(Object *p)
{
    unsigned int action = player_table_aura_action[p->player].motion;
    if (action == 0x310 || action == 0x386) {
        switch (p->state) {
        case 0:
            p->scale.x += 0.2f;
            if (!(3.0f > p->scale.x)) {
                p->scale.x = 3.0f;
                ++p->state;
            }
            p->scale.y = p->scale.z = p->scale.x;
            return;
        case 1:
            p->angle += 155;
            p->scale.x = 3.0f + 0.5f * math_sin_angle16((int)((float)p->angle * 65536.0f / 360.0f));
            p->scale.y = p->scale.z = p->scale.x;
            return;
        default:
            break;
        }
    } else
        object_destroy_and_unlink(p);
}
