/* @unit 0c07ac90-0c07bb70 @fill 00:EE */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_object.h"
extern void (*const actor_grab_attacker_handlers[])();
extern unsigned int game_frame_counter;
extern void actor_set_animation_pair(void *, int, int, int, int, int, int);
extern void actor_return_to_neutral(void *);
extern unsigned char anim_channels_update_playback(void *);
extern void anim_apply_root_motion_delta(void *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void effect_spawn_player_model_overlay(int, int);
extern float actor_hand_carry_heights[][2];
#define Actor Actor_s1
#define Model Model_s1
#define Rotation Rotation_s1
typedef Ang3 Rotation;
typedef struct {
    char pad00[0x90];
    Vec3 velocity;
    Vec3 acc;
} Model;
typedef struct Actor Actor;
struct Actor {
    signed char tag, player, kind;
    char pad03[0x12];
    signed char phase, phase_16;
    char pad17[5];
    short timer;
    char pad1e[0xa];
    Vec3 position;
    Rotation rotation;
    char pad40[0xd8];
    Model *models[2];
    char pad120[0xa];
    short angles[3];
    char pad130[0x35e5];
    signed char action;
    char pad3716[4];
    signed char airborne;
    char pad371b[0x29];
    signed char recovery;
    char pad3745[6];
    signed char active;
    char pad374c[0x24];
    Actor *partner;
    char pad3774[0xbc];
    short throw_facing;
};


void actor_grab_attacker_by_kind(Actor *e)
{
    actor_grab_attacker_handlers[e->kind](e);
}

#define RESET_MODELS(e)                                                                         \
    {                                                                                           \
        e->models[0]->acc.x = e->models[0]->acc.y = e->models[1]->acc.x = e->models[1]->acc.y = \
            1.0f;                                                                               \
        e->models[0]->velocity.y = e->models[1]->velocity.y = e->models[0]->velocity.z =        \
            e->models[1]->velocity.z = 1.0f;                                                    \
    }

#define POSE(e, n) actor_set_animation_pair(e, (e)->player, 0, n, (e)->player, 0, n)

void actor_grab_attacker_align_tick(Actor *e)
{
    float coordinate, scale;
    switch (e->phase) {
    case 0:
        if (!e->partner) {
            actor_return_to_neutral(e);
            return;
        }
        switch (e->kind) {
        case 8:
            if (e->airborne)
                POSE(e, 40);
            else
                POSE(e, 14);
            break;
        case 10:
            if (e->airborne)
                POSE(e, 34);
            else
                POSE(e, 14);
            break;
        default:
            POSE(e, 14);
            break;
        }
        RESET_MODELS(e);
        e->throw_facing = e->angles[2] ^ 15;
        scale = 100.0f;
        e->position.x =
            (coordinate = e->partner->position.x) - math_sin_angle16(e->rotation.y) * scale;
        e->position.z =
            (coordinate = e->partner->position.z) - math_cos_angle16(e->rotation.y) * scale;
        e->position.y = e->partner->position.y;
        e->partner->rotation.y = (unsigned short)(e->rotation.y + 0x8000);
        ++e->phase;
    case 1:
        if (anim_channels_update_playback(e)) {
            e->rotation.y = (unsigned short)(e->rotation.y + 0x8000);
            actor_return_to_neutral(e);
            e->models[0]->acc.x = e->models[0]->acc.y = e->models[1]->acc.x = e->models[1]->acc.y =
                1.0f;
            e->models[0]->velocity.y = e->models[1]->velocity.y = e->models[0]->velocity.z =
                e->models[1]->velocity.z = ((void)e->player, 1.0f);
            anim_channels_update_playback(e);
        } else {
            anim_apply_root_motion_delta(e);
        }
        break;
    }
    if (game_frame_counter % 12 == 0)
        effect_spawn_player_model_overlay(e->player, 0);
    e->active = 1;
}

void actor_grab_partner_recovery_tick(Actor *e)
{
    switch (e->phase) {
    case 0:
        switch (e->kind) {
        case 8:
            if (e->airborne)
                POSE(e, 41);
            else
                POSE(e, 15);
            break;
        case 10:
            if (e->airborne)
                POSE(e, 35);
            else
                POSE(e, 15);
            break;
        default:
            POSE(e, 15);
            break;
        }
        RESET_MODELS(e);
        e->timer = 10;
        ++e->phase;
    case 1:
        e->position.y -= 1.0f;
        if (!anim_channels_update_playback(e)) {
            anim_apply_root_motion_delta(e);
            if (!e->timer)
                return;
            if (e->partner->action != 33)
                goto reset;
            goto countdown;
        }
    reset:
        actor_return_to_neutral(e);
        return;
    countdown:
        --e->timer;
        break;
    }
}

void actor_carried_recovery_begin(Actor *e)
{
    ++e->phase_16;
    e->recovery = 20;
    e->timer = 0;
}

#undef RESET_MODELS
#undef POSE
#undef Actor
#define Actor Actor_s2
typedef ObjectHead Part;
typedef struct Actor Actor;
struct Actor {
    char pad_0[2];
    signed char kind; /* 0x02 */
    char pad_3[19];
    signed char phase; /* 0x16 */
    char pad_17[0x28 - 0x17];
    Vec3 position; /* 0x28 */
    char pad_34[4];
    int heading; /* 0x38 */
    char pad_3c[0xa4 - 0x3c];
    Vec3 *anchor; /* 0xa4 */
    char pad_a8[0xe4 - 0xa8];
    Part *hand; /* 0xe4 */
    char pad_e8[0x160 - 0xe8];
    float field_160; /* 0x160 */
    char pad_164[0x371a - 0x164];
    signed char airborne; /* 0x371a */
    char pad_371b[0x3728 - 0x371b];
    signed char grab_mode; /* 0x3728 */
    char pad_3729[2];
    signed char field_372b; /* 0x372b */
    signed char field_372c; /* 0x372c */
    char pad_372d[0x374a - 0x372d];
    signed char field_374a; /* 0x374a */
    char pad_374b[0x3756 - 0x374b];
    signed char field_3756; /* 0x3756 */
    char pad_3757[0x3770 - 0x3757];
    Actor *target; /* 0x3770 */
    char pad_3774[0x37e8 - 0x3774];
    float field_37e8; /* 0x37e8 */
    float field_37ec; /* 0x37ec */
    float field_37f0; /* 0x37f0 */
    char pad_37f4[0x382e - 0x37f4];
    short field_382e; /* 0x382e */
    char pad_3830[0x3858 - 0x3830];
    int field_3858; /* 0x3858 */
    int field_385c; /* 0x385c */
    int field_3860; /* 0x3860 */
};

void actor_hand_carried_tick(Actor *a)
{
    switch (a->grab_mode) {
    case 0:
    case 1:
        if (anim_channels_update_playback(a)) {
            actor_set_animation_pair(a, -1, 5, 33, -1, 5, 33);
            a->field_372c = 0;
            a->phase++;
            return;
        }
        break;
    case 2:
        if (anim_channels_update_playback(a)) {
            a->field_3756 = 60;
            a->field_374a = 60;
            a->field_382e = 0;
            actor_return_to_neutral(a);
        }
        a->position.y -= 2.0f;
        break;
    }
    anim_apply_root_motion_delta(a);
}

void actor_hand_carried_attach(Actor *a)
{
    a->field_372b = 1;
    a->anchor = &a->target->hand->position;
    a->field_37e8 = actor_hand_carry_heights[a->target->kind][a->target->airborne] * 53.3f;
    a->field_37ec = -22.5f;
    a->field_37f0 = -15.0f;
    a->field_3858 = 0x8000;
    a->field_385c = 0;
    a->field_3860 = 0;
    if (a->field_160)
        anim_channels_update_playback(a);
    a->position.x = a->target->position.x;
    a->position.y = a->target->position.y;
    a->position.z = a->target->position.z;
    a->heading = a->target->heading;
}

#undef Actor
typedef struct Actor Actor;
typedef struct {
    Part *hand;
    char pad4[0x3938 - 4];
} PlayerSlot;
struct Actor {
    signed char tag, player;
    char pad02[0x13];
    signed char phase, step;
    char pad18[4];
    short timer;
    char pad1e[0xa];
    Vec3 position;
    char pad34[4];
    int heading;
    char pad3c[0x10];
    Vec3 velocity;
    Vec3 acceleration;
    char pad64[0xc6];
    short angles[3];
    char pad130[0x35e5];
    signed char action;
    char pad3716[7];
    signed char stance;
    char pad371e[0xa];
    signed char grab_mode;
    char pad3729[0x1b];
    unsigned char presses;
    char pad3745[5];
    signed char flag374a;
    signed char flag374b;
    char pad374c[0x24];
    Actor *target;
    char pad3774[0xba];
    short w382e;
    short throw_facing;
};

extern PlayerSlot player_table_node2[];
extern char *player_hit_row_tables[];
extern int actor_landing_check(Actor *, int, int);
extern void actor_set_action(Actor *, int, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void actor_linked_strike_init(Actor *);
extern int actor_tick_press_counter(Actor *, unsigned char *);
extern void actor_apply_uniform_model_scale(Actor *, float);
extern void matrix_extract_origin_thunk(void *, void *);
extern void player_hit_apply_row_with_command(void *, int, char *);

void actor_carried_fall_until_land(Actor *p)
{
    if (!(p->velocity.y > 0.0f)) {
        if (actor_landing_check(p, 0, 0)) {
            actor_set_action(p, 6, 0);
            return;
        }
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    anim_channels_update_playback(p);
}

void actor_hand_carried_dispatch(Actor *p)
{
    unsigned int previous;
    unsigned char *counter;
    if (p->target->grab_mode) {
        actor_linked_strike_init(p);
        return;
    }
    if (p->grab_mode != 2) {
        if (p->target->stance != 1) {
            if (p->target->action == 26) {
                p->heading = (unsigned short)(p->target->heading + 0x8000);
                matrix_extract_origin_thunk(&player_table_node2[p->player].hand->position,
                                            &p->position);
                p->position.x =
                    p->target->position.x + 10.0f * math_sin_angle16(p->target->heading);
                p->position.z =
                    p->target->position.z + 10.0f * math_cos_angle16(p->target->heading);
                player_hit_apply_row_with_command(p->target, p->player,
                                                  player_hit_row_tables[0] + 440);
                return;
            }
            actor_set_action(p, 16, 8);
            return;
        } else if (p->step > 1) {
            counter = &p->presses;
            previous = *counter;
            actor_tick_press_counter(p, counter);
            if (previous != p->presses) {
                actor_apply_uniform_model_scale(p, 2.0f);
                p->timer = 20;
            }
            if (p->presses <= 0) {
                actor_set_action(p, 16, 8);
                return;
            }
            if (p->timer) {
                if (!--p->timer)
                    actor_apply_uniform_model_scale(p, 1.0f);
            }
        }
    }
    switch (p->step) {
    case 0:
        actor_carried_recovery_begin((void *)p);
        break;
    case 1:
        actor_hand_carried_tick((void *)p);
        break;
    case 2:
        actor_hand_carried_attach((void *)p);
        break;
    case 3:
        actor_carried_fall_until_land(p);
        break;
    }
    if (p->grab_mode != 2) {
        p->angles[0] = 0;
        p->angles[1] = 0;
        p->angles[2] = 0;
        p->target->target = p;
    } else {
        p->throw_facing = p->angles[2] ^ 15;
        p->flag374b = 1;
        p->w382e = 0;
        p->flag374a = 1;
    }
}

#undef Model
#define Model Model_s4
#define Actor Actor_s4
/* Partner throw states: start the carried throw (animation 146), turn back with the partner and drop its
   marker, lift the partner onto the hand point with its landing shake, and the 6-frame release. */
typedef ModelBlend Model;
typedef struct Actor Actor;
struct Actor {
    signed char tag, player;
    char pad2[18];
    signed char mode, phase;
    char pad16[0x20 - 0x16];
    short timer, count;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[0xa4 - 0x40];
    Vec3 *attach;
    char pada8[0xe4 - 0xa8];
    Part *hand;
    char pade8[0x118 - 0xe8];
    Model *models[2];
    char pad120[0x12e - 0x120];
    short hitmask;
    char pad130[0x135 - 0x130];
    signed char effect;
    char pad136[0x3721 - 0x136];
    unsigned char action;
    char pad3722[0x3729 - 0x3722];
    signed char carry_state;
    char pad372a;
    signed char carried;
    char pad372c[0x374b - 0x372c];
    signed char held;
    char pad374c[0x3770 - 0x374c];
    Actor *partner;
    char pad3774[0x378c - 0x3774];
    float radius;
    char pad3790[0x37e8 - 0x3790];
    Vec3 offset;
    char pad37f4[0x3830 - 0x37f4];
    short buttons;
    char pad3832[0x3858 - 0x3832];
    int rotation[3];
};
extern char *anim_command_bank_common[];
extern void matrix_extract_translation_vec3(Vec3 *, Vec3 *);
extern void vec3_transform_point_with_matrix(Vec3 *, Vec3 *);
extern int item_spawn_by_type(int, int, int, Vec3 *, int);
extern void actor_spawn_heavy_landing_effect(Actor *);
extern void player_env_cue_play_bank0(int, int);
extern void camera_slot_start_shake(int, int, int, int, int, int);
extern void actor_hit_apply_partner_row(Actor *, char *);

void actor_carry_throw_begin(Actor *p)
{
    actor_set_animation_pair(p, -1, 3, 146, -1, 3, 146);
    p->count = 0;
    if (p->action == 49 || p->action == 206)
        p->phase = 2;
    else
        p->phase++;
}

void actor_carry_throw_release(Actor *p)
{
    Vec3 pos;
    if (!p->count && !p->partner) {
        actor_return_to_neutral(p);
        return;
    }
    if (anim_channels_update_playback(p)) {
        p->heading = (unsigned short)(p->heading + 0x8000);
        actor_return_to_neutral(p);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        anim_channels_update_playback(p);
        return;
    }
    if (!(p->models[0]->frame < 36.0f) && !p->count) {
        p->count++;
        p->partner->phase++;
        switch (p->action) {
        case 50:
            matrix_extract_origin_thunk(&player_table_node2[p->partner->player].hand->position,
                                        &pos);
            pos.y += 100.0f;
            item_spawn_by_type(17, 0, 0, &pos, -1);
            break;
        }
    }
    anim_apply_root_motion_delta(p);
}

void actor_carry_drop_at_hand(Actor *p)
{
    p->attach = &p->partner->hand->position;
    matrix_extract_translation_vec3(p->attach, &p->position);
    vec3_transform_point_with_matrix(&p->offset, p->attach);
    p->position.x += p->offset.x;
    p->position.y += p->offset.y;
    p->position.z += p->offset.z;
    p->attach = 0;
    actor_spawn_heavy_landing_effect(p);
    player_env_cue_play_bank0(p->player, p->effect);
    camera_slot_start_shake(3, 1, 20, 10, 20, 0);
}

void actor_carry_throw_windup(Actor *p)
{
    int row;
    if (!p->partner) {
        actor_return_to_neutral(p);
        return;
    }
    anim_channels_update_playback(p);
    if (!(p->models[0]->frame < 35.0f)) {
        p->timer = 6;
        switch (p->partner->action) {
        case 49:
        default:
            row = 160;
            break;
        case 206:
            row = 161;
            break;
        }
        actor_hit_apply_partner_row(p, anim_command_bank_common[0] + row * 20);
        p->phase++;
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_carry_throw_recover(Actor *p)
{
    if (p->partner == 0) {
        actor_return_to_neutral(p);
        return;
    }
    if (p->timer == 6)
        actor_carry_drop_at_hand(p->partner);
    if (--p->timer == 0) {
        actor_set_animation_pair(p, -1, 3, 146, -1, 3, 146);
        p->heading = (unsigned short)(p->heading + 0x8000);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        anim_channels_update_playback(p);
        p->timer = 14;
        p->phase++;
    }
}

void actor_carry_throw_followthrough(Actor *p)
{
    if (!p->count && !p->partner) {
        actor_return_to_neutral(p);
        return;
    }
    if (anim_channels_update_playback(p)) {
        p->heading = (unsigned short)(p->heading + 0x8000);
        actor_return_to_neutral(p);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        anim_channels_update_playback(p);
        return;
    }
    if (!(p->models[0]->frame < 36.0f) && !p->count) {
        p->count++;
        p->partner->phase++;
    }
    anim_apply_root_motion_delta(p);
}

void actor_carry_throw_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_carry_throw_begin(p);
        break;
    case 1:
        actor_carry_throw_release(p);
        break;
    case 2:
        actor_carry_throw_windup(p);
        break;
    case 3:
        actor_carry_throw_recover(p);
        break;
    case 4:
        actor_carry_throw_followthrough(p);
        break;
    }
    p->buttons = p->hitmask ^ 15;
    p->held = 1;
    p->partner = 0;
}

void actor_carried_partner_hand_states(Actor *p)
{
    int action;
    if (p->partner->mode == 2 && p->partner->carry_state == 3) {
        switch (p->phase) {
        case 0:
            actor_set_animation_pair(p, -1, 4, 93, -1, 4, 93);
            p->phase++;
        case 1:
            p->carried = 1;
            p->attach = &p->partner->hand->position;
            p->offset.x = 0.0f;
            p->offset.y = 0.0f;
            p->offset.z = p->partner->radius * 180.0f;
            p->rotation[0] = 0x8000;
            p->rotation[1] = 0;
            p->rotation[2] = 0;
            anim_channels_update_playback(p);
            p->position.x = p->partner->position.x;
            p->position.y = p->partner->position.y;
            p->position.z = p->partner->position.z;
            p->heading = p->partner->heading;
            break;
        case 2:
            p->attach = &p->partner->hand->position;
            matrix_extract_translation_vec3(p->attach, &p->position);
            vec3_transform_point_with_matrix(&p->offset, p->attach);
            p->position.x += p->offset.x;
            p->position.y += p->offset.y;
            p->position.z += p->offset.z;
            p->attach = 0;
            actor_spawn_heavy_landing_effect(p);
            player_env_cue_play_bank0(p->player, p->effect);
            camera_slot_start_shake(3, 1, 20, 10, 20, 0);
            switch (p->partner->action) {
            case 48:
            default:
                action = 111;
                break;
            case 49:
                action = 157;
                break;
            case 50:
                action = 158;
                break;
            case 206:
                action = 159;
                break;
            }
            player_hit_apply_row_with_command(p->partner, p->player,
                                              anim_command_bank_common[0] + action * 20);
            return;
        }
    } else {
        actor_return_to_neutral(p);
        return;
    }
    p->partner->partner = p;
}

#undef Model
#undef Actor
typedef struct Actor5 {
    char pad0[2];
    signed char kind;
    char pad3[0x3729 - 3];
    signed char carry_state;
    char pad372a[0x3770 - 0x372a];
    struct Actor5 *partner;
} Actor5;
extern int actor_update_animation_flags(void *);
extern void (*const actor_carried_victim_handlers[])();

void actor_grab_carry_state_dispatch(Actor5 *p)
{
    if (actor_update_animation_flags(p) == 0) {
        switch (p->carry_state) {
        case 0:
        case 1:
            actor_grab_attacker_by_kind((void *)p);
            break;
        case 2:
            actor_grab_attacker_align_tick((void *)p);
            break;
        case 3:
            actor_carry_throw_dispatch((void *)p);
            break;
        }
    }
}

void actor_carried_state_dispatch(Actor5 *p)
{
    if (actor_update_animation_flags(p) == 0) {
        switch (p->carry_state) {
        case 0:
            actor_carried_victim_handlers[p->partner->kind](p);
            break;
        case 1:
            actor_hand_carried_dispatch((void *)p);
            break;
        case 2:
            actor_grab_partner_recovery_tick((void *)p);
            break;
        case 3:
            actor_carried_partner_hand_states((void *)p);
            break;
        }
    }
}
