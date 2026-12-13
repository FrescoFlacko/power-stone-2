/* @unit 0c06ed36-0c06ee64 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelBlend Model;
typedef struct Object {
    char pad0[22];
    signed char phase;
    char pad17[5];
    short timer, wait;
    char pad20[8];
    Vec3 position;
    char pad34[24];
    Vec3 velocity, acceleration;
    char pad64[0xb4];
    Model *m1, *m2;
    char pad120[0x3601];
    unsigned char kind;
} Object;
extern int collision_body_rising(Object *);
extern void actor_set_animation_pair(Object *, int, int, int, int, int, int);
extern float vector3_add_in_place(Vec3 *, Vec3 *);
extern int anim_channels_update_playback(Object *);
extern void actor_return_to_neutral(Object *);
void actor_airborne_recover_states(Object *p)
{
    switch (p->phase) {
    case 0:
        if (collision_body_rising(p)) {
            if (p->kind == 15)
                actor_set_animation_pair(p, -1, 3, 70, -1, 3, 70);
            else
                actor_set_animation_pair(p, -1, 3, 211, -1, 3, 211);
        } else {
            if (p->kind == 15)
                actor_set_animation_pair(p, -1, 3, 72, -1, 3, 72);
            else
                actor_set_animation_pair(p, -1, 3, 213, -1, 3, 213);
        }
        p->wait = 20;
        p->m1->blend94 = p->m1->blend98 = 6.0f;
        p->m2->blend94 = p->m2->blend98 = 6.0f;
        ++p->phase;
        break;
    case 1:
        if (p->timer) {
            vector3_add_in_place(&p->position, &p->velocity);
            vector3_add_in_place(&p->velocity, &p->acceleration);
            --p->timer;
        } else {
            p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
        }
        anim_channels_update_playback(p);
        if (p->wait)
            --p->wait;
        if (!p->wait)
            actor_return_to_neutral(p);
        break;
    }
}
