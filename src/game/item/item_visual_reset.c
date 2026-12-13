/* @unit 0c0da95c-0c0dade0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Reveal and hidden-placement callbacks of the stage actor run by dispatcher 0c0daa94 (same code as the item pair at 0c0d409c). */
typedef Ang3s Angles;
typedef Vec3i Vec;
typedef struct Item {
    char pad0;
    signed char player;
    signed char slot;
    char pad3[17];
    signed char state;
    signed char phase;
    char pad16[6];
    short timer;
    char pad1e[10];
    Vec position;
    int pitch, heading, spin;
    float scale_x, scale_y, scale_z;
    char pad4c[88];
    void *parent;
    signed char visible;
    char pada9[125];
    signed char flag_126;
    char pad127[3];
    Angles angles;
    char pad130[48];
    float frames;
    char pad164[696];
    unsigned char kind;
    signed char mode;
    char pad41e[2];
    short count;
    signed char marker, owner, layer;
} Item;
typedef struct {
    signed char animation;
    char pad1[7];
    short frames;
    char rest[42];
} ItemAttr;
extern ItemAttr item_definition_anims[];
int item_apply_model_and_clear_masks(Item *, int);
void item_enter_state(Item *, signed char, signed char);

void stage_actor_daa94_reveal_blink(Item *p)
{
    Angles *a;
    switch (p->phase) {
    case 0:
        a = &p->angles;
        a->x = a->z = a->y = 0;
        p->phase++;
    case 1:
        p->visible = (p->timer & 4) >> 2;
        if (--p->timer <= 0) {
            item_enter_state(p, 2, p->player);
            p->visible = 1;
            item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
            p->scale_x = p->scale_y = p->scale_z = 1.0f;
        }
    }
}

void stage_actor_daa94_hidden_placement(Item *p, Vec *position, int heading)
{
    Angles *a;
    switch (p->phase) {
    case 0:
        p->timer = 300;
        p->visible = 0;
        p->position = *position;
        p->heading = heading;
        p->phase++;
        p->spin = 0;
        p->pitch = 0;
        p->parent = 0;
        item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
        a = &p->angles;
        a->y = 0;
        a->z = 0;
        a->x = 0;
    case 1:
        if (--p->timer <= 0) {
            item_enter_state(p, 0, p->player);
            p->visible = 0;
            a = &p->angles;
            a->y = 0;
            a->z = 0;
            a->x = 0;
            p->timer = 60;
        }
    }
}
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define UB(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define S(p, o) (*(short *)((char *)(p) + (o)))
#define L(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
typedef Vec3 EffectVector;
extern EffectVector stage_actor_daa94_positions[];
extern int stage_actor_daa94_headings[];
extern void item_dispatch_ground_motion(Item *);
extern void item_finish_ground_contact(Item *);
extern void item_attach_to_player_slot(Item *);
extern void item_held_variant_dispatch(Item *);
extern void item_recoil_arc_dispatch(Item *);
extern void item_floor_anim_kind_dispatch(Item *);
extern void item_floor_kind_dispatch(Item *);
extern void item_release_slot_and_free(Item *);
extern void object_destroy_and_unlink(Item *);
void item_reset_visual_state(void *actor);

extern signed char stage_area;

void stage_actor_init_mode_dispatch(Item *e)
{
    Angles *a;
    switch (e->state) {
    case 0:
        switch (e->phase) {
        case 0:
            e->kind = 195;
            e->layer = 16;
            e->count = (int)(e->frames = (float)item_definition_anims[e->kind].frames);
            e->marker = 0;
            e->owner = -1;
            e->flag_126 = 0;
            item_enter_state(e, 0, e->player);
            item_apply_model_and_clear_masks(e, item_definition_anims[e->kind].animation);
            a = &e->angles;
            a->x = 0;
            a->y = 0;
            a->z = 0;
            *(EffectVector *)&e->position = stage_actor_daa94_positions[e->slot];
            e->heading = (int)((float)stage_actor_daa94_headings[e->slot] * 65536.0f / 360.0f);
            e->timer = 1;
            ++e->phase;
            /* fall through */
        case 1:
            if (--e->timer == 0) {
                e->angles.z = -1;
                e->visible = 1;
                ++e->state;
                e->phase = 0;
            }
            break;
        }
        break;
    case 1:
        switch (e->mode) {
        case 0:
            stage_actor_daa94_reveal_blink(e);
            break;
        case 1:
            stage_actor_daa94_hidden_placement(
                e, (Vec *)&stage_actor_daa94_positions[e->slot],
                (int)((float)stage_actor_daa94_headings[e->slot] * 65536.0f / 360.0f));
            break;
        case 2:
            item_dispatch_ground_motion(e);
            if (stage_area != 2)
                ++e->state;
            break;
        case 3:
            item_finish_ground_contact(e);
            break;
        case 4:
            item_attach_to_player_slot(e);
            break;
        case 5:
            item_held_variant_dispatch(e);
            break;
        case 6:
            item_recoil_arc_dispatch(e);
            break;
        case 7:
            item_floor_anim_kind_dispatch(e);
            break;
        case 8:
            item_floor_kind_dispatch(e);
            break;
        case 9:
        case 10:
            item_reset_visual_state(e);
            break;
        case 11:
            item_release_slot_and_free(e);
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
    }
}

extern int actor_find_tagged_opponent_b(int);
extern void stage_spawn_twin_shards(int, int);
extern void audio_send_indexed_command_pair(int, int);
extern int item_spawn_random_thrown(int, int, int);
typedef struct {
    char pad0;
    signed char player;
    char pad2[38];
    int position[3];
    char pad34[116];
    signed char active;
    char pada9[3];
    short flags;
    char padae[124];
    short angles[3];
    char pad130[748];
    unsigned char item;
    signed char mode;
} ResetItem;

void item_reset_visual_state(void *actor)
{
    ResetItem *p = (ResetItem *)actor;
    if (actor_find_tagged_opponent_b((int)p) == 0 || p->mode == 9) {
        stage_spawn_twin_shards((int)p, 48);
        audio_send_indexed_command_pair(41, 0);
    }
    item_spawn_random_thrown((int)p->position, 0, 0);
    item_enter_state((Item *)p, 1, p->player);
    item_apply_model_and_clear_masks((Item *)p, item_definition_anims[p->item].animation);
    p->angles[0] = p->angles[2] = p->angles[1] = 0;
    p->flags = 15;
    p->active = 0;
}
