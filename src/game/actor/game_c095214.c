/* @unit 0c095214-0c095334 @fill 00 */
#include "ps2_render.h"
typedef ModelBlend Model;
typedef struct Object {
    signed char flags, id;
    char pad2[19];
    signed char phase, pad16, kind;
    char pad18[0x118 - 0x18];
    Model *models[2];
    char pad120[0x371a - 0x120];
    signed char powered;
} Object;
extern unsigned char anim_channels_update_playback(Object *);
extern void actor_create_attached_visual(Object *, int);
extern void actor_set_animation_pair(Object *, int, int, int, int, int, int);
/* manual: separate action cases and chained model weights reproduce the original layout. */
void actor_paired_held_anim6_loop_states(Object *o)
{
    switch (o->phase) {
    case 0:
        switch (o->kind) {
        case 0:
            if (!o->powered)
                actor_set_animation_pair(o, o->id, 6, 2, o->id, 6, 2);
            else {
                actor_set_animation_pair(o, o->id, 6, 11, o->id, 6, 11);
                actor_create_attached_visual(o, 0);
            }
            break;
        case 1:
            if (!o->powered)
                actor_set_animation_pair(o, o->id, 6, 3, o->id, 6, 3);
            else {
                actor_set_animation_pair(o, o->id, 6, 11, o->id, 6, 11);
                actor_create_attached_visual(o, 0);
            }
            break;
        case 2:
            actor_set_animation_pair(o, o->id, 6, 4, o->id, 6, 4);
            break;
        case 3:
            actor_set_animation_pair(o, o->id, 6, 5, o->id, 6, 5);
            break;
        }
        o->models[0]->blend9c = o->models[0]->blenda0 = o->models[1]->blend9c =
            o->models[1]->blenda0 = 1.0f;
        o->models[0]->blend94 = o->models[1]->blend94 = o->models[0]->blend98 =
            o->models[1]->blend98 = 1.0f;
        anim_channels_update_playback(o);
        o->phase++;
        break;
    case 1:
        anim_channels_update_playback(o);
        break;
    }
}
