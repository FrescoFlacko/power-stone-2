/* @unit 0c0d7818-0c0d7d0c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
/* Stage actor run by stage_actor_d7950_update: the reveal and hidden-placement callbacks (same code as the item pair at 0c0d409c),
   the actor update that places it and dispatches its item states, and the two reset-with-effect states. */
typedef Ang3s Angles;
typedef Vec3i Vec;
typedef struct Item {
    char pad0;
    signed char player;
    signed char index;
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
    char pada9[3];
    short flags;
    char padae[22];
    char *flag_a;
    char *flag_b;
    char padcc[90];
    signed char hit;
    char pad127[3];
    Angles angles;
    char pad130[48];
    float health;
    char pad164[696];
    unsigned char kind;
    signed char item_state;
    char pad41e[2];
    short hit_points;
    signed char hit_count;
    signed char last_hitter;
    signed char material;
} Item;
typedef struct {
    signed char animation;
    char pad1[7];
    short health;
    char rest[42];
} ItemAttr;
extern ItemAttr item_definition_anims[];
extern Vec stage_actor_d7950_positions[];
extern int stage_actor_d7950_headings[];
extern GameState game_state;
extern signed char stage_area;
int item_apply_model_and_clear_masks(Item *, int);
void item_enter_state(Item *, signed char, signed char);
void stage_spawn_twin_shards(Item *, int);
void audio_send_indexed_command_pair(int, int);
int item_spawn_random_thrown(Vec *, int, int);
extern void item_dispatch_ground_motion(Item *);
extern void item_finish_ground_contact(Item *);
extern void item_attach_to_player_slot(Item *);
extern void item_held_variant_dispatch(Item *);
extern void item_recoil_arc_dispatch(Item *);
extern void item_floor_anim_kind_dispatch(Item *);
extern void item_floor_kind_dispatch(Item *);
extern void object_destroy_and_unlink(Item *);
void stage_item_reset_with_effect(Item *e);
void stage_item_reset_visual_flags(Item *e);

void stage_actor_d7950_reveal_blink(Item *p)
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

void stage_actor_d7950_hidden_placement(Item *p, Vec *position, int heading)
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

void stage_actor_d7950_update(Item *p)
{
    Angles *a;
    int index;
    switch (p->state) {
    case 0:
        switch (p->phase) {
        case 0:
            p->kind = 195;
            p->material = 17;
            p->health = (float)item_definition_anims[p->kind].health;
            p->hit_points = (int)p->health;
            p->hit_count = 0;
            p->last_hitter = -1;
            p->hit = 0;
            item_enter_state(p, 0, p->player);
            item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
            a = &p->angles;
            a->z = a->y = a->x = 0;
            p->position = stage_actor_d7950_positions[p->index];
            p->heading = (int)((float)stage_actor_d7950_headings[p->index] * 65536.0f / 360.0f);
            index = p->index;
            if (index >= 9 && index <= 14)
                p->timer = 1800;
            else
                p->timer = 1;
            p->phase++;
        case 1:
            if (--p->timer == 0) {
                p->angles.z = -1;
                p->visible = 1;
                p->state++;
                p->phase = 0;
                return;
            }
        }
        break;
    case 1:
        switch (p->item_state) {
        case 0:
            stage_actor_d7950_reveal_blink(p);
            break;
        case 1:
            stage_actor_d7950_hidden_placement(
                p, &stage_actor_d7950_positions[p->index],
                (int)((float)stage_actor_d7950_headings[p->index] * 65536.0f / 360.0f));
            break;
        case 2:
            item_dispatch_ground_motion(p);
            *p->flag_a = 1;
            *p->flag_b = 1;
            break;
        case 3:
            item_finish_ground_contact(p);
            break;
        case 4:
            item_attach_to_player_slot(p);
            break;
        case 5:
            item_held_variant_dispatch(p);
            break;
        case 6:
            item_recoil_arc_dispatch(p);
            break;
        case 7:
            item_floor_anim_kind_dispatch(p);
            break;
        case 8:
            item_floor_kind_dispatch(p);
            break;
        case 9:
        case 10:
            stage_item_reset_with_effect(p);
            break;
        case 11:
            stage_item_reset_visual_flags(p);
            break;
        }
        if (game_state.position_set == 2 && p->index >= 0 && p->index <= 8)
            p->state++;
        if (game_state.position_set == 2 && p->index >= 9 && p->index <= 14)
            p->state++;
        break;
    default:
        object_destroy_and_unlink(p);
    }
}

void stage_item_reset_with_effect(Item *e)
{
    Angles *r;
    stage_spawn_twin_shards(e, 29);
    audio_send_indexed_command_pair(40, 0);
    item_spawn_random_thrown(&e->position, 0, 0);
    item_enter_state(e, 1, e->player);
    item_apply_model_and_clear_masks(e, item_definition_anims[e->kind].animation);
    r = &e->angles;
    r->y = 0;
    r->z = 0;
    r->x = 0;
    e->flags = 15;
    e->visible = 0;
    if (stage_area > 0 && e->index >= 0 && e->index <= 8)
        e->state++;
}
void stage_item_reset_visual_flags(Item *e)
{
    Angles *r;
    item_enter_state(e, 1, e->player);
    item_apply_model_and_clear_masks(e, item_definition_anims[e->kind].animation);
    r = &e->angles;
    r->y = 0;
    r->z = 0;
    r->x = 0;
    e->flags = 15;
    e->visible = 0;
    if (stage_area > 0 && e->index >= 0 && e->index <= 8)
        e->state++;
}
