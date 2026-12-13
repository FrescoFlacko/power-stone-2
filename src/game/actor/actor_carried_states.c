/* @unit 0c0778d4-0c077a0c @fill 00 */
#include "ps2_actor_tables.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelBlend Node;
typedef ModelPart Model;
typedef struct Actor Actor;
struct Actor {
    char pad_0[1];
    signed char player; /* 0x01 */
    char pad_2[20];
    signed char phase; /* 0x16 */
    char pad_17[0x28 - 0x17];
    Vec3 position; /* 0x28 */
    char pad_34[0x4c - 0x34];
    Vec3 velocity; /* 0x4c */
    Vec3 acceleration; /* 0x58 */
    char pad_64[0x118 - 0x64];
    Node *nodes[2]; /* 0x118 */
    char pad_120[0x130 - 0x120];
    signed char busy; /* 0x130 */
    char pad_131[0x372c - 0x131];
    signed char field_372c; /* 0x372c */
};
extern PlayerModelColumn player_table_node2[];
extern void actor_hit_compute_launch_velocity(Actor *);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern signed char actor_launch_check_wall_bounce(Actor *);
extern int actor_launch_check_landing(Actor *);
extern void actor_bounce_land_impact(Actor *);
extern void actor_landing_enter_snap(Actor *);
extern unsigned char anim_channels_update_playback(Actor *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);

void actor_carried_start(Actor *a)
{
    actor_hit_compute_launch_velocity(a);
    matrix_extract_origin_thunk(player_table_node2[a->player].model->transform, &a->position);
    actor_set_animation_pair(a, -1, 4, 92, -1, 4, 92);
    a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
        1.0f;
    a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
        1.0f;
    a->field_372c = 0;
    a->phase++;
}

void actor_carried_tick(Actor *a)
{
    if (!actor_launch_check_wall_bounce(a)) {
        switch (actor_launch_check_landing(a)) {
        case 1:
            actor_bounce_land_impact(a);
            return;
        case 2:
            actor_landing_enter_snap(a);
            return;
        }
        anim_channels_update_playback(a);
        vector3_add_in_place(&a->position, &a->velocity);
        vector3_add_in_place(&a->velocity, &a->acceleration);
    }
}

void actor_carried_update(Actor *a)
{
    if (a->phase > 0 && a->busy) {
        return;
    }
    switch (a->phase) {
    case 0:
        actor_carried_start(a);
        break;
    case 1:
        actor_carried_tick(a);
        break;
    }
}
