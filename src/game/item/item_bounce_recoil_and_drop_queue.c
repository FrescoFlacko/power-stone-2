/* @unit 0c0cb6a4-0c0cc064 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_item.h"
typedef struct {
    signed char visible;
    char pad01[0x6c - 1];
    Vec3 position;
    int pitch, spin, yaw;
    float scale_x, scale_y, scale_z;
} BouncePart;
typedef struct {
    signed char tag, player;
    char pad02[19];
    signed char phase;
    char pad16[5];
    signed char kind;
    short timer, spin_timer;
    char pad20[8];
    Vec3 position;
    int pitch, heading, spin;
    float scale_x, scale_y, scale_z;
    float vx, vy, vz, ax, ay, az;
    char pad64[0xa8 - 0x64];
    signed char visible;
    char padA9[0xc4 - 0xa9];
    BouncePart *parts[4];
    char padD4[0x12c - 0xd4];
    short delay;
    struct {
        short bits;
    } flags;
    char pad130[0x41c - 0x130];
    unsigned char model_kind;
    signed char drop_state;
    char pad41e[6];
    signed char queue_slot;
} BounceActor;
typedef struct {
    char pad0[63];
    signed char drop_suppressed;
    char pad40[4];
    signed char arena_mode;
    char pad45[104 - 69];
    union {
        unsigned int counter;
        unsigned char phase;
    } tick;
    char pad6c[358 - 108];
    signed char enabled;
    char pad167[4];
    signed char slot;
} BouncePlayerState;
extern BouncePlayerState game_state;
extern signed char stage_item_queue_count[1];
extern int effect_model_bank;
extern int math_atan_angle16(float);
extern int collision_regions_heading_wall_probe(BounceActor *, float, int, int, int *);
extern void item_bounce_apply_round_mask(BounceActor *e);
extern int item_bounce_reflect_wall_velocity(BounceActor *e);
extern void item_bounce_set_uniform_scale(BounceActor *e);
extern signed char item_definition_anims[];
extern unsigned int game_frame_counter;
extern int item_apply_model_and_clear_masks(void *, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void item_enter_state(void *, int, int);
extern int item_surface_contact_kind(BounceActor *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void item_bounce_start_by_kind(BounceActor *item);
extern void item_bounce_tick_first_air_phase(BounceActor *item);
extern void item_bounce_tick_second_air_phase(BounceActor *item);
extern void item_bounce_dispatch_phase(BounceActor *item);
extern void item_timed_recoil_initialize(BounceActor *item);
extern void item_timed_recoil_tick_motion(BounceActor *item);
extern void item_timed_recoil_tick_blink(BounceActor *item);
extern void item_timed_recoil_dispatch_phase(BounceActor *item);
extern int item_check_floor_drop(char *);
extern void item_poll_drop_update_gate(char *);
extern void item_finish_ground_contact(char *);
extern void item_attach_to_player_slot(char *);
extern void item_held_variant_dispatch(char *);
extern void item_recoil_arc_dispatch(char *);
extern void item_floor_anim_kind_dispatch(char *);
extern void item_floor_kind_dispatch(char *);
extern void item_release_slot_and_free(char *);
extern void stage_slot_enqueue_pending_value(int);
extern void item_drop_dispatch_state(BounceActor *e);
int model_bank_get_part_count(int, int);
void *object_create_with_initializer(int, int, int);
int model_bank_bind_single_part(int, int, int, int);
void item_animation_flags_clear(int);
void item_assign_slot(int, int);

int stage_item_pool_pop_queued(void);

void item_bounce_apply_round_mask(BounceActor *e)
{
    if (game_state.enabled) {
        *(short *)((char *)e + 0x12e) |= 1 << game_state.slot;
    }
}

int item_bounce_reflect_wall_velocity(BounceActor *e)
{
    int heading;
    int wall;
    if (e->vx == 0.0f)
        e->vx = 0.000001f;
    heading = math_atan_angle16(-e->vz / e->vx) & 0xffff;
    if (e->vx < 0.0f)
        heading += 0x8000;
    heading = (unsigned short)(0x4000 + heading);
    if (collision_regions_heading_wall_probe(e, 0.0f, heading, 0x4000, &wall)) {
        float reverse = -0.7f, retain = 0.7f;
        switch ((wall + 0x2000) & 0xc000) {
        case 0:
        case 0x8000:
            e->vx *= retain;
            e->vz *= reverse;
            break;
        case 0x4000:
        case 0xc000:
            e->vx *= reverse;
            e->vz *= retain;
            break;
        }
        return 1;
    }
    return 0;
}

void item_bounce_set_uniform_scale(BounceActor *e)
{
    e->scale_x = e->scale_y = e->scale_z = 1.5f;
}

void item_bounce_start_by_kind(BounceActor *item)
{
    item->visible = 1;
    item_bounce_set_uniform_scale(item);
    item_apply_model_and_clear_masks(
        item, item_definition_anims[(unsigned short)item->model_kind * (unsigned short)52]);
    item_bounce_apply_round_mask(item);
    item->delay = 0;
    switch (item->kind) {
    default:
        item->vx = item->vz = item->vy = item->ax = item->az = item->ay = 0.0f;
        item->vy = 20.0f;
        item->ay = -2.0f;
        item->phase++;
        break;
    case 1:
        item->phase = 2;
        break;
    case 5:
        item->vy = 20.0f;
        item->ay = -2.0f;
        item->heading = 0x4000;
        item->vx = math_sin_angle16(item->heading) * 5.0f;
        item->vz = math_cos_angle16(item->heading) * 5.0f;
        item->ax = item->az = 0.0f;
        item->phase = 2;
        break;
    case 6:
        item->vy = 20.0f;
        item->ay = -2.0f;
        item->heading = 0x4000;
        item->vx = math_sin_angle16(item->heading) * 13.0f;
        item->vz = math_cos_angle16(item->heading) * 13.0f;
        item->ax = item->az = 0.0f;
        item->phase = 2;
        break;
    }
}

void item_bounce_tick_first_air_phase(BounceActor *item)
{
    if (item->vy < 0.0f && item_surface_contact_kind(item)) {
        item_enter_state(item, 2, item->player);
        return;
    }
    item_bounce_reflect_wall_velocity(item);
    vector3_add_in_place(&item->position, (Vec3 *)&item->vx);
    vector3_add_in_place((Vec3 *)&item->vx, (Vec3 *)&item->ax);
}

void item_bounce_tick_second_air_phase(BounceActor *item)
{
    if (item->vy < 0.0f && item_surface_contact_kind(item)) {
        item_enter_state(item, 2, item->player);
        return;
    }
    item_bounce_reflect_wall_velocity(item);
    vector3_add_in_place(&item->position, (Vec3 *)&item->vx);
    vector3_add_in_place((Vec3 *)&item->vx, (Vec3 *)&item->ax);
}

void item_bounce_dispatch_phase(BounceActor *item)
{
    switch (item->phase) {
    case 0:
        item_bounce_start_by_kind(item);
        break;
    case 1:
        item_bounce_tick_first_air_phase(item);
        break;
    case 2:
        item_bounce_tick_second_air_phase(item);
        break;
    }
}

void item_timed_recoil_initialize(BounceActor *item)
{
    item->vx = item->vz = item->vy = item->ax = item->az = item->ay = 0.0f;
    item_bounce_set_uniform_scale(item);
    item->vy = 0.0f;
    item->ay = -2.0f;
    item_apply_model_and_clear_masks(
        item, item_definition_anims[(unsigned short)item->model_kind * (unsigned short)52]);
    item_bounce_apply_round_mask(item);
    item->timer = 1080;
    item->spin_timer = 0;
    item->parts[0]->visible = 1;
    item->parts[1]->visible = 1;
    item->parts[2]->visible = 1;
    item->parts[3]->visible = 1;
    item->phase++;
}

void item_timed_recoil_tick_motion(BounceActor *item)
{
    int hit;
    float scale;
    if (--item->timer < 180) {
        item->visible = item->timer % 2;
        if (!item->timer) {
            item_enter_state(item, 11, 0);
            return;
        }
    }
    if ((hit = item_surface_contact_kind(item)) != 0) {
        if (hit == 2) {
            item_enter_state(item, 3, item->player);
            return;
        }
        item->vy = 0.0f;
        item->ay = -2.0f;
    }
    item->position.y += item->vy;
    item->vy += item->ay;
    item->parts[0]->position.y =
        math_sin_angle16((int)((float)(item->spin_timer++ * 6) * 65536.0f / 360.0f + 0.5f) &
                         65535) *
        10.0f;
    item->parts[0]->spin -= 364;
    item->parts[1]->position = item->parts[0]->position;
    item->parts[2]->position = item->parts[0]->position;
    item->parts[1]->pitch += 182;
    item->parts[1]->spin += 364;
    item->parts[2]->visible = game_state.tick.phase & 1;
    scale = (float)(game_state.tick.counter % 7 + 1) * 0.1f;
    item->parts[3]->scale_x = scale;
    item->parts[3]->scale_y = scale;
    item->parts[3]->scale_z = scale;
}

void item_timed_recoil_tick_blink(BounceActor *item)
{
    item->visible = item->timer % 2;
    if (--item->timer == 0) {
        item_enter_state(item, 11, 0);
        return;
    }
    item->parts[0]->position.y =
        math_sin_angle16((int)((float)(game_frame_counter * 6U) * 65536.0f / 360.0f)) * 7.0f;
    item->parts[0]->spin += 182;
}

void item_timed_recoil_dispatch_phase(BounceActor *item)
{
    switch (item->phase) {
    case 0:
        item_timed_recoil_initialize(item);
        break;
    case 1:
        item_timed_recoil_tick_motion(item);
        break;
    case 2:
        item_timed_recoil_tick_blink(item);
        break;
    }
}

void item_drop_dispatch_state(BounceActor *e)
{
    if (e->drop_state != 10) {
        if (!game_state.drop_suppressed && game_state.arena_mode == 1)
            item_enter_state(e, 11, 0);
        item_check_floor_drop((void *)e);
    }
    switch (e->drop_state) {
    case 0:
        item_bounce_dispatch_phase(e);
        break;
    case 1:
        item_poll_drop_update_gate((void *)e);
        break;
    case 2:
        item_timed_recoil_dispatch_phase(e);
        break;
    case 3:
        item_finish_ground_contact((void *)e);
        break;
    case 4:
        item_attach_to_player_slot((void *)e);
        break;
    case 5:
        item_held_variant_dispatch((void *)e);
        break;
    case 6:
        item_recoil_arc_dispatch((void *)e);
        break;
    case 7:
        item_floor_anim_kind_dispatch((void *)e);
        break;
    case 8:
        item_floor_kind_dispatch((void *)e);
        break;
    case 9:
    case 10:
        item_release_slot_and_free((void *)e);
        break;
    case 11:
        stage_slot_enqueue_pending_value(e->queue_slot);
        item_release_slot_and_free((void *)e);
        break;
    }
}

/* The constructor uses the same actor handle as the state handlers. */
typedef struct {
    signed char visible;
    char pad01[5];
    short hint;
    char pad08[0x70 - 8];
    float y;
} DrawPart;
typedef struct DropActor DropActor;
struct DropActor {
    char pad00[4];
    void (*tick)(BounceActor *);
    char pad08[0x1b - 8];
    signed char state;
    char pad1c[40 - 28];
    Vec3 position;
    char pad34[0x4c - 52];
    float vx, vy, vz, ax, ay, az;
    char pad64[0xa9 - 0x64];
    unsigned char render_flags;
    char padAA[2];
    short mode;
    char padAE[0xc4 - 0xae];
    DrawPart *part0, *part1, *part2, *part3;
    char padD4[0x41c - 0xd4];
    unsigned char kind, drop_state;
    char pad41e[2];
    unsigned short radius;
    char pad422[2];
    signed char variant;
};
extern ItemInfo item_definitions[];
typedef struct {
    char pad00[2];
    signed char kind;
    char pad03[0x374d - 3];
    signed char queued;
    signed char queue[3];
} DropPlayer;

DropActor *item_spawn_drop_actor(int kind, int variant, int state, int pos, int owner)
{
    DropActor *e;
    int seen;
    struct {
        int kind, state, pos, key, offset;
        signed char model;
    } saved;
    (void)&saved;
    saved.kind = kind;
    saved.state = state;
    saved.pos = pos;
    saved.model =
        ((ItemInfo *)((char *)item_definitions + (saved.offset = saved.kind * 52)))->model;
    seen = model_bank_get_part_count((saved.key = saved.model), effect_model_bank);
    if (seen > 0) {
        seen = model_bank_get_part_count(28, effect_model_bank);
    }
    if (seen > 0)
        goto check_variant;
    goto fail;
check_variant:
    if (variant >= 7)
        variant = 0;
    if ((e = object_create_with_initializer(9, 0, 4)) == 0)
        goto fail;
    {
        int (*configure)(int, int, int, int) = model_bank_bind_single_part;
        configure((int)e->part0, variant, saved.key, effect_model_bank);
        configure((int)e->part1, 0, 28, effect_model_bank);
        configure((int)e->part2, 1, 28, effect_model_bank);
        configure((int)e->part3, 2, 28, effect_model_bank);
    }
    e->tick = item_drop_dispatch_state;
    e->mode = 31;
    e->render_flags = 64;
    item_bounce_set_uniform_scale((BounceActor *)e);
    e->drop_state = 0;
    e->kind = saved.kind;
    e->variant = variant;
    e->state = saved.state;
    item_animation_flags_clear((int)e);
    item_apply_model_and_clear_masks(e, item_definitions[(unsigned short)e->kind].anim);
    item_bounce_apply_round_mask((BounceActor *)e);
    e->radius = ((ItemInfo *)((char *)item_definitions + saved.offset))->life;
    e->position = *(Vec3 *)saved.pos;
    e->part0->hint = 21;
    e->part1->hint = 7;
    e->part2->hint = 32;
    e->part3->hint = 17;
    e->part3->y = -50.0f;
    e->part0->visible = 1;
    e->part1->visible = 0;
    e->part2->visible = 0;
    e->part3->visible = 0;
    if (0U) {
        e->mode = effect_model_bank;
        e->mode = effect_model_bank;
        e->mode = effect_model_bank;
        e->variant = 0;
        model_bank_bind_single_part((int)e->part0, 1, 28, effect_model_bank);
    }
    item_assign_slot((int)e, owner);
    return e;
fail:
    stage_slot_enqueue_pending_value(variant);
    return 0;
}

int item_launch_style_drop(int pos, int heading, int variant, float speed)
{
    DropActor *e;
    float divisor;
    signed char style;
    int angle;
    (void)&pos;
    (void)&style;
    (void)&angle;
    angle = heading;
    style = variant;
    if ((e = item_spawn_drop_actor(193, style, 1, pos, -1)) != 0) {
        divisor = 46.153846740722656f;
        e->vx = math_sin_angle16(angle) * speed / divisor;
        e->vz = math_cos_angle16(angle) * speed / divisor;
        e->ax = e->az = 0.0f;
        e->vy = 30.0f;
        e->ay = -1.3f;
        return 1;
    }
    return 0;
}

int item_transfer_stage_queue(DropPlayer *e)
{
    int kind = e->kind;
    int item;
    if (kind != 12 && kind != 13) {
        if (stage_item_queue_count[0] <= 0) {
            /* The stage has no queued items to take. */
        } else if (e->queued < 3) {
            if ((item = stage_item_pool_pop_queued()) >= 0) {
                e->queue[e->queued] = item;
                ++e->queued;
                return 1;
            }
        }
    }
    return 0;
}
