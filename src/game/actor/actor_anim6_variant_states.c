/* @unit 0c09818c-0c098368 @fill 00 */
#include "ps2_render.h"
/* Action states that start the animation-6 variant chosen by the substate, reset the blends, then wait. */
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player;
    char pad2[0x15 - 2];
    signed char phase, pad16, sub;
    char pad18[0x118 - 0x18];
    Model *models[2];
    char pad120[0x371a - 0x120];
    signed char alt_variant;
} Actor;

extern unsigned char anim_channels_update_playback(Actor *);
extern void actor_return_to_neutral(Actor *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);

void actor_anim6_pick_by_sub(Actor *p)
{
    switch (p->phase) {
    case 0:
        if (p->sub)
            actor_set_animation_pair(p, p->player, 6, 0, p->player, 6, 0);
        else
            actor_set_animation_pair(p, p->player, 6, 1, p->player, 6, 1);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->phase++;
        break;
    case 1:
        if (anim_channels_update_playback(p))
            actor_return_to_neutral(p);
        break;
    }
}

void actor_anim6_variant_by_sub(Actor *p)
{
    switch (p->phase) {
    case 0:
        switch (p->sub) {
        case 0:
            if (!p->alt_variant)
                actor_set_animation_pair(p, p->player, 6, 2, p->player, 6, 2);
            else
                actor_set_animation_pair(p, p->player, 6, 6, p->player, 6, 6);
            break;
        case 1:
            if (!p->alt_variant)
                actor_set_animation_pair(p, p->player, 6, 3, p->player, 6, 3);
            else
                actor_set_animation_pair(p, p->player, 6, 6, p->player, 6, 6);
            break;
        case 2:
            actor_set_animation_pair(p, p->player, 6, 4, p->player, 6, 4);
            break;
        case 3:
            actor_set_animation_pair(p, p->player, 6, 5, p->player, 6, 5);
            break;
        }
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        anim_channels_update_playback(p);
        p->phase++;
        break;
    case 1:
        anim_channels_update_playback(p);
        break;
    }
}
