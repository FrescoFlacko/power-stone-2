/* @unit 0c0d45cc-0c0d522c @fill 00 -extra=a=400 */
#include "ps2_item.h"
#include "ps2_math.h"
#include "ps2_actor.h"
typedef struct Part {
    char pad0[6];
    short flags;
    char pad8[32];
    float matrix[17];
    Vec3 position;
    int rot_x, rot_y;
    char pad128[12];
    float alpha;
} Part;
typedef struct Item Item;
struct Item {
    signed char active, owner, kind, b3;
    char pad4[16];
    signed char phase;
    signed char state, b22, b23, b24, b25;
    signed char b26, pad27;
    short timer;
    short timer2;
    short ticks;
    char pad34[6];
    Vec3 position;
    char pad52[4];
    int angle;
    char pad60[16];
    Vec3 velocity, acceleration;
    char pad100[0xa8 - 100];
    signed char b168, pad169, b170, b171;
    short flags_ac;
    char padae[0xb4 - 0xae];
    float red, green, blue;
    char padc0[4];
    Part *part_c4, *model, *part_cc;
    struct {
        char pad0[8];
        int value;
    } * link_d0;
    char padd4[0x126 - 0xd4];
    signed char b126;
    char pad127;
    short owner_mask;
    short masks[3];
    signed char flash_timer, pad131, hit;
    char pad133[0x160 - 0x133];
    float health;
    char pad164[0x41c - 0x164];
    unsigned char type;
    signed char mode;
    short pad41e;
    short count;
};
typedef struct {
    char pad0;
    signed char index;
    char pad2[54];
    int angle;
    char pad3c[0x3715 - 0x3c];
    signed char action;
    char pad3716[0x3721 - 0x3716];
    unsigned char held_type;
    char pad3722[0x376c - 0x3722];
    Item *held;
    char pad3770[0x3938 - 0x3770];
} Player;
typedef struct {
    int kind;
    char pad4[4];
    float scale, back, up;
    Vec3 offset;
    char pad20[12];
    Vec3 effect;
} HoldEffect;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern float stage_fall_out_y;
extern ItemLifeColumn item_definition_values[];
extern struct {
    short heading;
    char pad2[0x2f6];
} player_camera_headings[];
extern Vec3 item_mode_home_positions[];
extern HoldEffect item_carried_glow_config;
extern float item_home_reset_health;
extern int common_model_bank;
extern void item_enter_state(Item *, signed char, signed char);
extern int item_apply_model_and_clear_masks(Item *, int);
extern int item_surface_contact_kind(Item *);
extern int actor_stick_held(Player *);
extern int actor_stick_heading(Player *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void vec3_transform_vector_with_matrix(Vec3 *, float *);
extern void vec3_transform_point_with_matrix(Vec3 *, float *);
extern void effect_spawn_stage_contact_trail(int, int, Vec3 *, Vec3 *);
extern void smoke_puff_spawn_rgb_scaled_accel(Vec3 *, float, float, float, float, float);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern int rand(void);
extern void effect_puff_sequence_spawn_raised(Vec3 *);
extern int item_spawn_random_thrown(Vec3 *, int, int);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern int model_bank_update_object_bounds(Item *, int, int);
extern struct {
    char pad[48];
} item_mode_uv_shifts[];
extern int round_is_active_stage_three(void);
extern void item_animation_flags_clear(Item *);
extern void mesh_shift_uv_with_wrap(int, void *);
extern void object_destroy_and_unlink(Item *);

void item_hit_damage_flash_update(Item *e)
{
    if (e->hit) {
        e->hit = 0;
        if (e->mode != 10 && e->mode != 0 && e->mode != 1) {
            if (!(e->health > 0.0f)) {
                e->health = 80.0f;
                e->count = 0;
                item_enter_state(e, 10, e->owner);
                e->b170 = 1;
                e->b171 = 5;
                return;
            } else {
                e->flash_timer = 10;
            }
        } else {
            e->health = 80.0f;
            e->count = item_definition_values[(unsigned char)e->type].life;
        }
    }
    if (e->flash_timer) {
        e->green = e->blue = 0.3f;
        e->flash_timer--;
    } else {
        e->red = e->green = e->blue = 1.0f;
    }
}

int item_steer_fall_with_owner(Item *e)
{
    Player *pl = &player_table[e->owner];
    int target, delta;
    if (actor_stick_held(pl)) {
        target =
            (unsigned short)(player_camera_headings[pl->index].heading + actor_stick_heading(pl));
        delta = target;
        delta = (unsigned short)(delta - e->angle);
        if (delta & 0x8000)
            delta |= 0xffff0000;
        if (delta <= -273)
            e->angle -= 273;
        else if (delta >= 273)
            e->angle += 273;
        else
            e->angle += delta / 2;
        e->velocity.z = math_cos_angle16(e->angle) * 5.0f;
        e->velocity.x = math_sin_angle16(e->angle) * 5.0f;
        e->position.x += e->velocity.x;
        e->position.z += e->velocity.z;
        e->b25 = 1;
    } else {
        e->velocity.x = 0.0f;
        e->velocity.z = 0.0f;
        e->b25 = 0;
    }
    if (item_surface_contact_kind(e)) {
        e->velocity.y = 0.0f;
        e->acceleration.y = -2.0f;
    }
    e->position.y += e->velocity.y;
    e->velocity.y += e->acceleration.y;
    if (!(e->position.y > stage_fall_out_y)) {
        item_enter_state(e, 0, e->owner);
        return -1;
    }
    e->model->rot_y = pl->angle - e->angle;
    return 0;
}

void item_home_reset_countdown_tick(Item *e)
{
    switch (e->state) {
    case 0:
        e->position = item_mode_home_positions[0];
        e->angle = 0;
        e->part_c4->rot_y = 0;
        e->model->rot_y = 0;
        e->count = item_definition_values[(unsigned char)e->type].life;
        e->health = item_home_reset_health;
        e->state++;
        e->timer = 420;
        e->b126 = 1;
        e->b25 = 0;
        e->b168 = 0;
    case 1:
        if (--e->timer <= 0) {
            item_enter_state(e, 1, e->owner);
            e->b170 = 1;
            e->b171 = 5;
        }
    }
}

void item_rise_then_drop_tick(Item *e)
{
    switch (e->state) {
    case 0:
        item_apply_model_and_clear_masks(e, 56);
        e->b126 = 1;
        e->masks[2] |= 0xff;
        e->timer = 180;
        e->b25 = 0;
        e->state++;
        e->b168 = 1;
    case 1:
        if (--e->timer <= 0) {
            item_enter_state(e, 2, e->owner);
            e->b170 = 1;
            e->b171 = 5;
            item_apply_model_and_clear_masks(e, 56);
            e->masks[2] |= 0xff;
            e->b126 = 3;
            e->b25 = 0;
            e->timer2 = 0;
            e->velocity.y = 0.0f;
            e->acceleration.y = -2.0f;
        } else {
            e->position.z += 5.0f;
            e->b25 = 1;
        }
    }
}

void item_drop_to_floor_tick(Item *e)
{
    switch (e->state) {
    case 0:
        item_enter_state(e, 2, e->owner);
        e->b170 = 1;
        e->b171 = 5;
        item_apply_model_and_clear_masks(e, 56);
        e->masks[2] |= 0xff;
        e->b126 = 3;
        e->b25 = 0;
        e->state++;
    case 1:
        if (item_surface_contact_kind(e)) {
            e->velocity.y = 0.0f;
            e->acceleration.y = -2.0f;
        }
        e->position.y += e->velocity.y;
        e->velocity.y += e->acceleration.y;
        if (!(e->position.y > stage_fall_out_y))
            item_enter_state(e, 0, e->owner);
        break;
    }
}

void item_held_tick(Item *e)
{
    Player *pl = &player_table[e->owner];
    switch (e->state) {
    case 0:
        e->b25 = 0;
        e->b170 = 1;
        e->b171 = 5;
        e->state++;
    case 1:
        if (pl->held_type != e->type || pl->action != 31) {
            item_enter_state(e, 2, e->owner);
            e->b170 = 1;
            e->b171 = 5;
            return;
        }
    }
    pl->held = e;
}

void item_carried_steer_tick(Item *e)
{
    Player *pl = &player_table[e->owner];
    if (pl->held_type != e->type || pl->action != 31) {
        item_enter_state(e, 2, e->owner);
        e->b170 = 1;
        e->b171 = 5;
        item_apply_model_and_clear_masks(e, 56);
        e->b126 = 3;
        e->masks[2] |= 0xff;
        return;
    }
    switch (e->state) {
    case 0:
        item_enter_state(e, 5, e->owner);
        e->b170 = 1;
        e->b171 = 5;
        item_apply_model_and_clear_masks(e, 56);
        e->b126 = 3;
        e->owner_mask = 1 << e->owner;
        e->masks[2] |= 0xff;
        e->masks[2] &= ~(1 << e->owner);
        e->b25 = 0;
        e->state++;
    case 1:
        if (item_steer_fall_with_owner(e))
            return;
    }
    pl->held = e;
}

void item_carried_glow_tick(Item *e)
{
    Player *pl = &player_table[e->owner];
    HoldEffect *cfg = &item_carried_glow_config;
    Vec3 pos, dir;
    if (!item_steer_fall_with_owner(e)) {
        switch (e->state) {
        case 0:
            e->b170 = 1;
            e->b171 = 5;
            pos = cfg->offset;
            vec3_transform_vector_with_matrix(&pos, e->model->matrix);
            dir.x = 0.0f;
            dir.y = cfg->up;
            dir.z = cfg->back;
            vec3_transform_point_with_matrix(&dir, e->model->matrix);
            effect_spawn_stage_contact_trail(e->owner, cfg->kind, &pos, &dir);
            pos = cfg->effect;
            vec3_transform_vector_with_matrix(&pos, e->model->matrix);
            smoke_puff_spawn_rgb_scaled_accel(&pos, 0.1f, 0.1f, 0.1f, cfg->scale, 2.0f);
            e->part_cc->flags |= 16;
            e->part_cc->alpha = 0.5f;
            audio_send_indexed_command_pair(70, &e->position);
            e->state++;
            break;
        case 1:
            e->part_cc->alpha += 0.02f;
            if (!(1.0f > e->part_cc->alpha)) {
                e->part_cc->alpha = 1.0f;
                e->part_cc->flags &= 0xffef;
                item_enter_state(e, 5, e->owner);
                e->b170 = 1;
                e->b171 = 5;
            }
            break;
        }
        pl->held = e;
    }
}

void item_burst_bounce_tick(Item *e)
{
    int angle;
    Vec3 p;
    switch (e->state) {
    case 0:
        e->b170 = 1;
        e->b171 = 5;
        item_apply_model_and_clear_masks(e, 56);
        e->b126 = 3;
        e->masks[2] |= 0xff;
        audio_send_indexed_command_pair(76, 0);
        e->timer = 60;
        e->b25 = 0;
        angle = (rand() % 16) << 12;
        e->timer2 = 20;
        e->velocity.z = math_cos_angle16(angle) * 5.0f;
        e->velocity.x = math_sin_angle16(angle) * 5.0f;
        e->velocity.y = (float)e->timer2;
        e->timer2 *= 0.75f;
        e->state++;
    case 1:
        if (!(e->timer & 7)) {
            p = e->position;
            p.x += (float)(rand() % 32 - 16) * 4.0f;
            p.z += (float)(rand() % 32 - 16) * 4.0f;
            p.y += (float)(rand() % 32 - 16) * 1.0f + -100.0f;
            effect_puff_sequence_spawn_raised(&p);
        }
        if (e->timer == 10) {
            e->b168 = 0;
            item_spawn_random_thrown(&e->position, 0, 0);
        }
        if (e->timer == 60)
            audio_send_indexed_command_pair(80, &e->position);
        if (e->timer < 60) {
            e->model->position.y -= math_sin_angle16(e->timer << 13);
            e->model->rot_x += -91;
            e->model->rot_y += 364;
            e->part_cc->rot_x += 364;
            e->velocity.y -= 1.0f;
            vector3_add(&e->model->position, &e->model->position, &e->velocity);
            if (e->velocity.y < 0.0f && !(e->model->position.y > 0.0f)) {
                e->model->position.y = 0.0f;
                e->velocity.y = (float)e->timer2;
                e->timer2 *= 0.75f;
            }
        }
        if (--e->timer <= 0) {
            effect_puff_sequence_spawn_raised(&e->position);
            model_bank_update_object_bounds(e, 81, common_model_bank);
            item_enter_state(e, 0, e->owner);
            e->position = item_mode_home_positions[0];
            e->b168 = 0;
            e->b126 = 1;
        }
    }
}

void item_mode_dispatch_tick(Item *e)
{
    int mode;
    switch (e->phase) {
    case 0:
        e->b168 = 0;
        e->flags_ac |= 512;
        e->red = e->green = e->blue = 1.0f;
        e->b3 = 0;
        e->kind = 0;
        e->type = 199;
        e->b25 = 0;
        item_enter_state(e, 0, e->owner);
        e->b126 = 1;
        item_animation_flags_clear(e);
        e->acceleration.y = -2.0f;
        e->position = item_mode_home_positions[0];
        e->phase++;
    case 1:
        if (!round_is_active_stage_three()) {
            mode = e->mode;
            if (mode != 9 && mode != 10 && mode != 6 && mode != 7) {
                e->red = e->green = e->blue = 1.0f;
                break;
            }
        }
        item_hit_damage_flash_update(e);
        mesh_shift_uv_with_wrap(e->link_d0->value, &item_mode_uv_shifts[e->b25]);
        if (e->b25 != 0) {
            ++e->ticks;
            if ((e->ticks & 15) == 0)
                audio_send_indexed_command_pair(75, &e->position);
        } else if (e->b25 == 0 && e->b25 != e->b26) {
            audio_send_indexed_command_pair(76, &e->position);
        }
        e->b26 = e->b25;
        switch (e->mode) {
        case 0:
            item_home_reset_countdown_tick(e);
            break;
        case 1:
            item_rise_then_drop_tick(e);
            break;
        case 2:
            item_drop_to_floor_tick(e);
            break;
        case 4:
            item_held_tick(e);
            break;
        case 5:
            item_carried_steer_tick(e);
            break;
        case 7:
            item_carried_glow_tick(e);
            break;
        case 3:
        case 6:
        case 9:
        case 10:
            item_burst_bounce_tick(e);
            break;
        case 11:
            object_destroy_and_unlink(e);
            break;
        }
    }
}
