/* @unit 0c07810c-0c078c48 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
typedef struct {
    char pad[8];
    unsigned char palette;
} Palette;
typedef struct Actor Actor;
struct Actor {
    char pad_0[1];
    signed char player; /* 0x01 */
    char pad_2[19];
    signed char substep; /* 0x15 */
    signed char phase; /* 0x16 */
    signed char step; /* 0x17 */
    char pad_18[4];
    short timer; /* 0x1c */
    short timer2; /* 0x1e */
    short field_20; /* 0x20 */
    short field_22; /* 0x22 */
    char pad_24[4];
    Vec3 position; /* 0x28 */
    int pitch; /* 0x34 */
    int heading; /* 0x38 */
    char pad_3c[16];
    Vec3 velocity; /* 0x4c */
    Vec3 acceleration; /* 0x58 */
    char pad64[0xac - 0x64];
    unsigned short flags_ac; /* 0xac */
    char padae[2];
    float lift; /* 0xb0 */
    char padb4[0x118 - 0xb4];
    ModelBlend *nodes[2]; /* 0x118 */
    char pad120[0x12e - 0x120];
    short facing; /* 0x12e */
    signed char blocked; /* 0x130 */
    signed char pending; /* 0x131 */
    char pad_132[0x135 - 0x132];
    signed char contact; /* 0x135 */
    char pad_136[0x17c - 0x136];
    float field_17c; /* 0x17c */
    char pad180[0x418 - 0x180];
    Palette *palette; /* 0x418 */
    char pad41c[0x42c - 0x41c];
    unsigned short flags; /* 0x42c */
    char pad42e[0x446 - 0x42e];
    signed char flag_446; /* 0x446 */
    signed char flag_447; /* 0x447 */
    char pad_448[0x371a - 0x448];
    signed char airborne; /* 0x371a */
    char pad_371b[0x3728 - 0x371b];
    signed char field_3728; /* 0x3728 */
    char pad_3729;
    signed char field_372a; /* 0x372a */
    signed char field_372b;
    signed char field_372c; /* 0x372c */
    char pad372d[0x373f - 0x372d];
    signed char partner; /* 0x373f */
    char pad3740[0x3744 - 0x3740];
    signed char field_3744[2]; /* 0x3744 */
    signed char field_3746; /* 0x3746 */
    char pad3747[0x3749 - 0x3747];
    signed char field_3749; /* 0x3749 */
    char pad374a;
    signed char active; /* 0x374b */
    char pad_374c[0x375a - 0x374c];
    signed char mode_375a; /* 0x375a */
    char pad375b[0x378c - 0x375b];
    float spread; /* 0x378c */
    union {
        struct {
            float x, z;
        } point;
        float coordinate[2];
    } anchor; /* 0x3790 */
    char pad3798[0x380c - 0x3798];
    Vec3 goal; /* 0x380c */
    char pad3818[0x382a - 0x3818];
    short field_382a; /* 0x382a */
    short field_382c; /* 0x382c */
    char pad382e[2];
    short throw_facing; /* 0x3830 */
};
/* Launch move 33: start, emit the launch effect, swing up and around the target heading, then fly until landing
   or a catch; actor_launch_move33_dispatch dispatches the phase and ends the move when the hold input is released. */
extern void player_sfx_play(int, int);
extern void player_voice_play(Actor *, int);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void particle_effect_spawn_by_kind(Actor *, Vec3 *, int);
typedef struct {
    union {
        short angle;
        int whole;
    } u;
    char pad[756];
} PlayerAngle;
extern PlayerAngle player_camera_headings[];
extern unsigned char anim_channels_update_playback(Actor *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int actor_launch_check_landing(Actor *);
extern void camera_slot_start_shake(int, int, int, int, int, int);
extern void actor_spawn_heavy_landing_effect(Actor *);
extern void actor_clear_valid_unless_subtype32(Actor *);
extern void effect_spawn_pop_shrink(Vec3 *, int);
extern void actor_landing_enter_snap(Actor *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void actor_set_action(Actor *, int, int);
extern int actor_tick_press_counter(Actor *, signed char *);
extern int actor_hit_enter_tech_recovery(Actor *);

typedef struct {
    Actor *actor;
    char pad[14644];
} Player;
typedef FighterBlock ActorSlot;
extern Player player_table_node2[];
extern GamePlayer player_table[];
#define player_table ((ActorSlot *)player_table) /* this unit's view */
void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
float vector3_length(Vec3 *);
void item_player_attachment_spawn(Actor *);
extern int rand(void);
extern void smoke_puff_spawn_rgb_single(Vec3 *, float, float, float, float);
extern void effect_pair_spawn_with_palette(Actor *, int);
extern int actor_landing_check(Actor *, int, int);
extern void actor_return_to_neutral(Actor *);
extern float math_signed_sqrt(float);
extern void player_hit_reenter_command_state(ActorSlot *, int);
void actor_launch_move33_start(Actor *a)
{
    actor_set_animation_pair(a, -1, 5, 33, -1, 5, 33);
    a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
        1.0f;
    a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
        1.0f;
    a->timer = 180;
    a->timer2 = 0;
    a->velocity.y = 2.2f;
    a->position.y += 15.0f;
    player_voice_play(a, 63);
    player_sfx_play(a->player, 41);
    a->field_3746 = 20;
    a->phase++;
}

void actor_launch_emit_effect_step(Actor *a)
{
    particle_effect_spawn_by_kind(a, &a->position, 2);
    a->phase++;
}

void actor_launch_swing_tick(Actor *a)
{
    int angle;

    anim_channels_update_playback(a);
    a->heading += 728;
    a->position.y += a->velocity.y;
    angle = (unsigned short)(player_camera_headings[a->player].u.angle + 0x4000);
    a->timer2 += 6;
    a->position.x += math_sin_angle16((int)((float)a->timer2 * 65536.0f / 360.0f)) *
                     math_sin_angle16(angle) * 8.0f;
    a->position.z += math_sin_angle16((int)((float)a->timer2 * 65536.0f / 360.0f)) *
                     math_cos_angle16(angle) * 8.0f;
    if (--a->timer == 0) {
        player_sfx_play(a->player, 42);
        actor_set_animation_pair(a, -1, 5, 47, -1, 5, 47);
        a->velocity.x = a->velocity.z = a->acceleration.x = a->acceleration.z = 0.0f;
        a->acceleration.y = -2.0f;
        a->phase++;
    }
}

void actor_launch_fall_tick(Actor *a)
{
    switch (actor_launch_check_landing(a)) {
    case 1:
        a->velocity.y = 11.6f;
        a->acceleration.y = -0.97f;
        actor_set_animation_pair(a, -1, 4, 42, -1, 4, 42);
        a->phase++;
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        actor_spawn_heavy_landing_effect(a);
        actor_clear_valid_unless_subtype32(a);
        if (a->contact != 2)
            effect_spawn_pop_shrink(&a->position, a->heading);
        return;
    case 2:
        actor_landing_enter_snap(a);
        return;
    default:
        anim_channels_update_playback(a);
        vector3_add_in_place(&a->position, &a->velocity);
        vector3_add_in_place(&a->velocity, &a->acceleration);
        return;
    }
}

void actor_launch_bounce_tick(Actor *a)
{
    if (actor_launch_check_landing(a)) {
        a->field_372c = 0;
        actor_set_action(a, 14, a->field_372c);
        return;
    }
    anim_channels_update_playback(a);
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
}

void actor_launch_move33_dispatch(Actor *a)
{
    if (a->phase == 2 && !actor_tick_press_counter(a, a->field_3744 + 2)) {
        actor_hit_enter_tech_recovery(a);
        return;
    }
    switch (a->phase) {
    case 0:
        actor_launch_move33_start(a);
        break;
    case 1:
        actor_launch_emit_effect_step(a);
        break;
    case 2:
        actor_launch_swing_tick(a);
        break;
    case 3:
        actor_launch_fall_tick(a);
        break;
    case 4:
        actor_launch_bounce_tick(a);
        break;
    }
}

void actor_distance_attachment_spawn(Actor *p)
{
    Vec3 delta;
    float length;
    matrix_extract_origin_thunk(&player_table_node2[p->player].actor->position, &delta);
    delta.x = p->position.x - delta.x;
    delta.y = p->position.y - delta.y;
    delta.z = p->position.z - delta.z;
    length = vector3_length(&delta);
    if (length > 200.0f)
        actor_set_animation_pair(p, -1, 4, 0, -1, 4, 0);
    item_player_attachment_spawn(p);
}

void actor_smoke_puff_scatter(Actor *p)
{
    Vec3 v;
    int i;
    for (i = 0; i < 10; i++) {
        v.x = p->position.x + (float)(rand() % 120 - 60) * p->spread;
        v.z = p->position.z + (float)(rand() % 120 - 60) * p->spread;
        v.y = p->position.y + (float)(rand() % 100 - 50) * p->spread + 50.0f;
        smoke_puff_spawn_rgb_single(&v, 1.0f, 1.0f, 1.0f, 1.0f);
    }
}

void actor_smoke_hold_begin(Actor *p)
{
    p->timer = 150;
    player_voice_play(p, 63);
    player_sfx_play(p->player, 88);
    effect_pair_spawn_with_palette(p, p->palette->palette);
    actor_distance_attachment_spawn(p);
    actor_smoke_puff_scatter(p);
    p->field_3746 = 25;
    p->velocity.x = p->velocity.z = p->velocity.y = p->acceleration.x = p->acceleration.z =
        p->acceleration.y = 0.0f;
    p->acceleration.y = -2.0f;
    p->phase++;
}

void actor_smoke_hold_fall_tick(Actor *p)
{
    int collision;
    if (p->velocity.y < 0.0f && (collision = actor_landing_check(p, 0, 0)) != 0) {
        if (collision == 2) {
            actor_landing_enter_snap(p);
            return;
        }
        p->velocity.y = 0.0f;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (--p->timer <= 0) {
        actor_smoke_puff_scatter(p);
        actor_set_action(p, 16, 0);
    }
}

void actor_smoke_hold_dispatch(Actor *p)
{
    p->flags_ac |= 0x400;
    p->lift = 0.0f;
    if (p->phase && !actor_tick_press_counter(p, p->field_3744 + 2)) {
        actor_smoke_puff_scatter(p);
        p->lift = 1.0f;
        actor_return_to_neutral(p);
        return;
    }
    p->field_382c = 0;
    p->field_3749 = 2;
    switch (p->phase) {
    case 0:
        actor_smoke_hold_begin(p);
        break;
    case 1:
        actor_smoke_hold_fall_tick(p);
        break;
    }
}

void actor_anchor_orbit_begin(Actor *p)
{
    p->phase++;
    p->timer = 120;
    p->timer2 = 0;
    p->anchor.point.x = p->position.x;
    p->anchor.point.z = p->position.z;
    p->field_3746 = 22;
    player_voice_play(p, 63);
}

void actor_tick_anchor_orbit(Actor *p)
{
    float dx, dz, radius;
    float *base;
    if (math_signed_sqrt((base = p->anchor.coordinate, dx = p->position.x,
                          dx -= p->anchor.coordinate[0],
                          dx * dx + (dz = p->position.z - base[1], dz * dz))) > 10.0f) {
        p->anchor.point.x = p->position.x;
        p->anchor.point.z = p->position.z;
    }
    if (p->flags & 0x3c00)
        radius = 4.0f;
    else
        radius = 2.0f;
    if (p->timer & 2)
        radius *= -1.0f;
    p->position.x = p->anchor.point.x +
                    radius * math_sin_angle16(player_camera_headings[p->player].u.whole + 0x4000);
    p->position.z = p->anchor.point.z +
                    radius * math_cos_angle16(player_camera_headings[p->player].u.whole + 0x4000);
    if (--p->timer <= 0)
        player_hit_reenter_command_state(&player_table[p->partner], p->player);
}

void actor_anchor_orbit_dispatch(Actor *p)
{
    p->field_382c = 0;
    p->field_3749 = 2;
    if (p->phase > 0 && p->blocked)
        return;
    if (p->phase && !actor_tick_press_counter(p, p->field_3744 + 2)) {
        p->field_382a = 0;
        actor_return_to_neutral(p);
        return;
    }
    switch (p->phase) {
    case 0:
        actor_anchor_orbit_begin(p);
        break;
    case 1:
        actor_tick_anchor_orbit(p);
        break;
    }
}

void actor_rear_hop_begin(Actor *p)
{
    actor_set_animation_pair(p, -1, 4, 80, -1, 4, 80);
    p->nodes[0]->blend9c = p->nodes[0]->blenda0 = p->nodes[1]->blend9c = p->nodes[1]->blenda0 =
        1.0f;
    p->nodes[0]->blend94 = p->nodes[1]->blend94 = p->nodes[0]->blend98 = p->nodes[1]->blend98 =
        1.0f;
    p->timer = 0;
    p->velocity.x = p->velocity.z = p->velocity.y = p->acceleration.x = p->acceleration.z =
        p->acceleration.y = 0.0f;
    p->throw_facing = p->facing ^ 0x800;
    p->active = 1;
    p->phase++;
}

void actor_rear_hop_tick(Actor *p)
{
    anim_channels_update_playback(p);
    if (p->timer < 60)
        p->active = 1;
    switch (p->timer++) {
    case 44:
        p->velocity.x = math_sin_angle16(p->heading + 0x8000) * 5.71f;
        p->velocity.z = math_cos_angle16(p->heading + 0x8000) * 5.71f;
        break;
    case 52:
        p->acceleration.y = -2.5f;
        break;
    case 65:
        p->velocity.x = p->velocity.z = 0.0f;
        break;
    }
    switch (actor_launch_check_landing(p)) {
    case 1:
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        p->velocity.y = 16.0f;
        p->acceleration.y = -2.0f;
        p->velocity.x = p->velocity.z = 0.0f;
        p->field_372c = 0;
        actor_set_animation_pair(p, -1, 4, 66, -1, 4, 66);
        p->nodes[0]->blend9c = p->nodes[0]->blenda0 = p->nodes[1]->blend9c = p->nodes[1]->blenda0 =
            1.0f;
        p->nodes[0]->blend94 = p->nodes[1]->blend94 = p->nodes[0]->blend98 = p->nodes[1]->blend98 =
            1.0f;
        actor_spawn_heavy_landing_effect(p);
        actor_clear_valid_unless_subtype32(p);
        if (p->contact != 2)
            effect_spawn_pop_shrink(&p->position, p->heading);
        p->phase++;
        return;
    case 2:
        actor_landing_enter_snap(p);
        return;
    default:
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        break;
    }
}

void actor_rear_hop_land_tick(Actor *p)
{
    if (actor_launch_check_landing(p)) {
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        actor_set_action(p, 14, p->field_372c);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    anim_channels_update_playback(p);
}

void actor_rear_hop_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_rear_hop_begin(p);
        break;
    case 1:
        actor_rear_hop_tick(p);
        break;
    case 2:
        actor_rear_hop_land_tick(p);
        break;
    }
}
