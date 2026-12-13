/* @unit 0c08e0ac-0c08e1a0 @fill 00 */
#include "ps2_render.h"
typedef ModelBlend Model;
typedef struct {
    signed char flag, id;
    char pad2[19];
    signed char state;
    char pad16;
    signed char action;
    char pad18[256];
    Model *model[2];
    char pad120[13820];
    signed char mode;
} Object;
void actor_set_animation_pair(Object *, int, int, int, int, int, int);
int anim_channels_update_playback(Object *);
void actor_paired_grab_anim6_loop_states(Object *p)
{
    switch (p->state) {
    case 0:
        switch (p->action) {
        case 0:
            if (!p->mode) {
                actor_set_animation_pair(p, p->id, 6, 2, p->id, 6, 2);
            } else {
                actor_set_animation_pair(p, p->id, 6, 8, p->id, 6, 8);
            }
            break;
        case 1:
            actor_set_animation_pair(p, p->id, 6, 3, p->id, 6, 3);
            break;
        case 2:
            actor_set_animation_pair(p, p->id, 6, 4, p->id, 6, 4);
            break;
        case 3:
            actor_set_animation_pair(p, p->id, 6, 5, p->id, 6, 5);
            break;
        }
        p->model[0]->blend9c = p->model[0]->blenda0 = p->model[1]->blend9c = p->model[1]->blenda0 =
            1.0f;
        p->model[0]->blend94 = p->model[1]->blend94 = p->model[0]->blend98 = p->model[1]->blend98 =
            1.0f;
        anim_channels_update_playback(p);
        p->state++;
        break;
    case 1:
        anim_channels_update_playback(p);
        break;
    }
}
