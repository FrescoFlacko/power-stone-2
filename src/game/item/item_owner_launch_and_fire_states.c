/* @unit 0c0c57e0-0c0c6bbc @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_item.h"
#include "ps2_actor.h"
typedef Ang3 Rotation;
typedef ModelPart Model;
typedef struct {
    char pad0;
    signed char owner;
    char pad2[0x13];
    signed char phase;
    signed char step;
    char pad17[5];
    short timer;
    short frame;
    short count;
    short index;
    char pad24[4];
    Vec3 position;
    Rotation rotation;
    char pad40[12];
    Vec3 velocity, acceleration;
    char matrix[0x40];
    void *attachment;
    char pada8[0xc8 - 0xa8];
    Model *part;
    char padcc[0x12a - 0xcc];
    short masks[3];
    char pad130;
    signed char held;
    char pad132[0x404 - 0x132];
    void *ground;
    char pad408[0x41c - 0x408];
    unsigned char kind_41c;
    char pad41d[2];
    signed char variant;
    char pad420[4];
    signed char tag;
} Item;
typedef struct {
    char pad0;
    signed char id;
    signed char character;
    char pad3[0x25];
    Vec3 position;
    Rotation rotation;
    char pad40[0x36dc];
    signed char stance_variant;
    char pad371d[0x376c - 0x371d];
    void *holder;
    char pad3770[0x378c - 0x3770];
    float scale;
    char pad3790[0x7c];
    Vec3 target;
    char pad3818[0x120];
} Player;
typedef struct {
    float speed;
    short duration;
    char pad6[2];
} LaunchEntry;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern const ItemInfo item_definitions[];
extern const LaunchEntry item_launch_profiles[][16];

extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void vector3_normalize_in_place(float *);
extern void vector3_add_in_place(Vec3 *, const Vec3 *);
extern int item_apply_model_and_clear_masks(void *, int);
extern void actor_remap_variant_animation(void *, int);
extern int actor_find_tagged_opponent(Item *);
extern int collision_body_rising(void *);
extern int math_atan2_angle16(float, float);
extern void item_enter_state(Item *, int, int);
extern int item_surface_contact_kind(Item *);
extern int collision_regions_facing_max_top_y(Item *, float *, int, int, int);
extern float collision_body_upper_extent_or_zero(Item *);
extern void item_spawn_height_trailing_smoke(Item *);
extern int item_owner_grip_lost(Item *);
extern int item_animation_type_two_complete(Item *);
extern void player_sfx_play(int, int);
extern void matrix_extract_translation_vec3(void *, Vec3 *);
extern void effect_spawn_path_tracking_shot(int, Vec3 *, Rotation *, int);
extern void effect_spawn_reverse_hit_projectile(int, Vec3 *, Rotation *);
extern void effect_spark_launcher_spawn(int, Vec3 *, Rotation *, int);
extern void effect_spawn_flash_scale_fade(int, Vec3 *, Rotation *);
extern void effect_oppose_direction_spawn(int, Vec3 *, Rotation *);
extern void effect_spawn_owner_pair(Item *, Vec3 *, Rotation *);
extern void effect_spawn_masked_projectile(int, Vec3 *, Rotation *);
extern void effect_spin_launch_alt_spawn_series(int, Vec3 *, Rotation *);
extern void effect_spin_launch_spawn_series(int, Vec3 *, Rotation *);
extern void projectile_volley_spawn(Item *, Vec3 *, Rotation *, int);
extern void effect_spawn_masked_pair_by_kind(int, Vec3 *, Rotation *, int);
extern void effect_spark_launcher_alt_spawn(int, Vec3 *, Rotation *, int);
extern void effect_debris_piece_spawn(Vec3 *, int, int, int);
extern void effect_spawn_projectile_pulse(Vec3 *, int, int, int);

void item_place_and_aim_launch(Item *p)
{
    Player *player = &player_table[p->owner];
    float speed;
    Vec3 target;
    int character, index;
    p->position = player->position;
    if (item_definitions[p->kind_41c].launch_class == 7) {
        p->position.y += 150.0f * player->scale;
        p->position.x += (math_sin_angle16(player->rotation.y) * player->scale) * 50.0f;
        p->position.z += (math_cos_angle16(player->rotation.y) * player->scale) * 50.0f;
    } else {
        p->position.y += 170.0f * player->scale;
        p->position.x += (math_sin_angle16(player->rotation.y) * player->scale) * 110.0f;
        p->position.z += (math_cos_angle16(player->rotation.y) * player->scale) * 110.0f;
    }
    p->rotation = player->rotation;
    character = player_table[p->owner].character;
    index = character;
    if (character == 8 && player_table[p->owner].stance_variant)
        index = 12;
    if (!p->variant) {
        target = player_table[p->owner].target;
        target.y += 120.0f;
        target.x -= p->position.x;
        target.y -= p->position.y;
        target.z -= p->position.z;
        vector3_normalize_in_place((float *)&target);
        speed = item_launch_profiles[item_definitions[p->kind_41c].launch_profile][index].speed;
        p->velocity.x = target.x * speed;
        p->velocity.y = target.y * speed;
        p->velocity.z = target.z * speed;
        p->acceleration.z = 0.0f;
        p->acceleration.y = 0.0f;
        p->acceleration.x = 0.0f;
        p->timer =
            item_launch_profiles[item_definitions[p->kind_41c].launch_profile][index].duration;
    } else {
        speed = item_launch_profiles[item_definitions[p->kind_41c].launch_profile][index].speed;
        p->velocity.x = math_sin_angle16(player->rotation.y) * speed;
        p->velocity.z = math_cos_angle16(player->rotation.y) * speed;
        p->velocity.y = 0.0f;
        p->acceleration.x = p->acceleration.y = p->acceleration.z = p->acceleration.y = 0.0f;
        p->timer =
            item_launch_profiles[item_definitions[p->kind_41c].launch_profile][index].duration;
    }
}

void item_advance_timed_launch(Item *p)
{
    if (p->timer) {
        vector3_add_in_place(&p->position, &p->velocity);
        if (--p->timer == 0) {
            if (!(p->acceleration.y < 0.0f))
                p->acceleration.y = -2.0f;
        }
    } else {
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
    }
}

void item_enter_owner_launch(Item *p)
{
    p->attachment = 0;
    item_place_and_aim_launch(p);
    if (p->kind_41c == 54)
        p->timer = p->timer / 2;
    switch (p->kind_41c) {
    case 75:
        item_apply_model_and_clear_masks(p, 77);
        break;
    default:
        item_apply_model_and_clear_masks(p, item_definitions[p->kind_41c].sound);
        break;
    }
    actor_remap_variant_animation(p, item_definitions[p->kind_41c].remap);
    p->index = 180;
    p->phase++;
}

void item_enter_tagged_rest_state(Item *p)
{
    int opponent;
    if (p->kind_41c == 195 && p->tag == 16) {
        if ((opponent = actor_find_tagged_opponent(p)) != 0 &&
            !collision_body_rising(&player_table[opponent - 1])) {
            item_enter_state(p, 9, p->owner);
            return;
        }
    }
    item_enter_state(p, 10, p->owner);
}

void item_launch_flight_tick(Item *p)
{
    int contact;
    if (p->held != 0)
        goto fallback;
    if (!p->ground)
        goto spin;
    contact = item_surface_contact_kind(p);
    if (contact == 2) {
        item_enter_state(p, 3, p->owner);
        return;
    }
    switch (p->kind_41c) {
    case 64:
    case 65:
    case 75:
        break;
    default:
        if (contact == 1) {
            item_enter_state(p, 2, p->owner);
            return;
        }
    }
fallback:
    item_enter_tagged_rest_state(p);
    return;
spin:
    p->rotation.z += 0x71c;
    item_advance_timed_launch(p);
}

void item_enter_reverse_launch(Item *p)
{
    p->timer = 0;
    p->count = 2;
    p->index = 120;
    p->frame = 5;
    item_apply_model_and_clear_masks(p, item_definitions[p->kind_41c].sound);
    actor_remap_variant_animation(p, item_definitions[p->kind_41c].remap_alt);
    p->masks[2] &= ~(1 << p->owner);
    p->masks[0] &= ~64;
    if (p->variant == 2) {
        p->rotation = player_table[p->owner].rotation;
    } else {
        p->rotation = player_table[p->owner].rotation;
        p->rotation.y = (unsigned short)(p->rotation.y + 0x8000);
    }
    p->velocity.x = math_sin_angle16(p->rotation.y) * 20.0f;
    p->velocity.y = 0.0f;
    p->velocity.z = math_cos_angle16(p->rotation.y) * 20.0f;
    p->acceleration.x = p->acceleration.z = 0.0f;
    p->acceleration.y = -2.0f;
    p->phase++;
}

void item_reverse_launch_flight_tick(Item *p)
{
    float height;
    int angle;
    if (--p->index == 0) {
        if (p->kind_41c == 195) {
            if (p->tag == 16) {
                item_enter_state(p, 9, p->owner);
                return;
            }
        }
        item_enter_state(p, 10, p->owner);
        return;
    }
    if (--p->frame == 0)
        p->masks[0] |= 64;
    if (!p->held) {
        angle = math_atan2_angle16(p->velocity.x, p->velocity.z) & 0xffff;
        height = p->position.y + -100.0f;
        if (!collision_regions_facing_max_top_y(p, &height, 1040, angle, 0x4000))
            goto integrate;
        if (p->position.y + 100.0f > height) {
            p->position.y = height + collision_body_upper_extent_or_zero(p);
            goto integrate;
        }
    }
    if (p->kind_41c == 195 && p->tag == 16)
        item_enter_state(p, 9, p->owner);
    else
        item_enter_state(p, 10, p->owner);
    return;
integrate:
    if (collision_body_rising(p)) {
        p->velocity.y = 0.0f;
        item_spawn_height_trailing_smoke(p);
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void item_owner_launch_dispatch(Item *p)
{
    switch (p->variant) {
    case 0:
    case 1:
        switch (p->phase) {
        case 0:
            item_enter_owner_launch(p);
            break;
        case 1:
            item_launch_flight_tick(p);
            break;
        }
        if (--p->index == 0)
            item_enter_state(p, 11, p->owner);
        break;
    case 2:
    case 3:
        switch (p->phase) {
        case 0:
            item_enter_reverse_launch(p);
            break;
        case 1:
            item_reverse_launch_flight_tick(p);
            break;
        }
        break;
    }
}

#define AIM(radius, height, angle)                                    \
    position = player->position;                                      \
    position.x += radius * (math_sin_angle16(angle) * player->scale); \
    position.y += height * player->scale;                             \
    position.z += radius * (math_cos_angle16(angle) * player->scale)

void item_owner_projectile_fire_states(Item *p)
{
    Player *player = &player_table[p->owner];
    Vec3 position;
    if (item_owner_grip_lost(p)) {
        item_enter_state(p, 6, p->owner);
        return;
    }
    switch (p->phase) {
    case 0:
        switch (p->kind_41c) {
        case 1:
            position = player->position;
            if (!p->variant) {
                position.x += 100.0f * (math_sin_angle16(player->rotation.y) * player->scale);
                position.y += 156.0f * player->scale;
                position.z += 100.0f * (math_cos_angle16(player->rotation.y) * player->scale);
            } else {
                position.x +=
                    142.0f * (math_sin_angle16(player->rotation.y + -3276) * player->scale);
                position.y += 140.0f * player->scale;
                position.z +=
                    142.0f * (math_cos_angle16(player->rotation.y + -3276) * player->scale);
            }
            effect_spawn_path_tracking_shot(p->owner, &position, &player->rotation, 0);
            player_sfx_play(p->owner, 64);
            break;
        case 2:
            AIM(100.0f, 160.0f, player->rotation.y);
            effect_spawn_reverse_hit_projectile(p->owner, &position, &player->rotation);
            player_sfx_play(p->owner, 65);
            break;
        case 13:
            AIM(90.0f, 153.0f, player->rotation.y);
            effect_spark_launcher_spawn(p->owner, &position, &player->rotation, 1);
            effect_spawn_flash_scale_fade(p->owner, &position, &player->rotation);
            player_sfx_play(p->owner, 69);
            break;
        case 28:
            AIM(100.0f, 157.0f, player->rotation.y);
            effect_oppose_direction_spawn(p->owner, &position, &player->rotation);
            effect_spawn_flash_scale_fade(p->owner, &position, &player->rotation);
            player_sfx_play(p->owner, 116);
            break;
        case 34:
            AIM(100.0f, 160.0f, player->rotation.y);
            effect_spawn_owner_pair(p, &position, &player->rotation);
            player_sfx_play(p->owner, 65);
            break;
        case 40:
            AIM(150.0f, 160.0f, player->rotation.y);
            effect_spawn_masked_projectile(p->owner, &position, &player->rotation);
            player_sfx_play(p->owner, 90);
            break;
        case 51:
            AIM(15.0f, 123.0f, player->rotation.y);
            effect_spin_launch_alt_spawn_series(p->owner, &position, &player->rotation);
            player_sfx_play(p->owner, 110);
            break;
        case 52:
            AIM(15.0f, 123.0f, player->rotation.y);
            effect_spin_launch_spawn_series(p->owner, &position, &player->rotation);
            player_sfx_play(p->owner, 111);
            break;
        case 56:
            AIM(100.0f, 160.0f, player->rotation.y);
            projectile_volley_spawn(p, &position, &player->rotation, p->kind_41c - 56);
            player_sfx_play(p->owner, 115);
            break;
        case 57:
            AIM(100.0f, 160.0f, player->rotation.y);
            projectile_volley_spawn(p, &position, &player->rotation, p->kind_41c - 56);
            player_sfx_play(p->owner, 102);
            break;
        case 58:
            AIM(100.0f, 160.0f, player->rotation.y);
            projectile_volley_spawn(p, &position, &player->rotation, p->kind_41c - 56);
            player_sfx_play(p->owner, 117);
            break;
        case 59:
            AIM(100.0f, 160.0f, player->rotation.y);
            effect_spawn_masked_pair_by_kind(p->owner, &position, &player->rotation, 0);
            player_sfx_play(p->owner, 102);
            break;
        case 60:
            AIM(100.0f, 160.0f, player->rotation.y);
            effect_spawn_masked_pair_by_kind(p->owner, &position, &player->rotation, 1);
            player_sfx_play(p->owner, 102);
            break;
        case 61:
            AIM(100.0f, 160.0f, player->rotation.y);
            effect_spawn_masked_pair_by_kind(p->owner, &position, &player->rotation, 2);
            player_sfx_play(p->owner, 102);
            break;
        }
        item_animation_type_two_complete(p);
        switch (p->kind_41c) {
        case 56:
        case 57:
        case 58:
            p->phase++;
            break;
        case 51:
            p->timer = 6;
            p->phase = 2;
            break;
        case 52:
            p->timer = 12;
            p->phase = 3;
            break;
        case 13:
            p->timer = 6;
            p->frame = 4;
            p->phase = 4;
            break;
        default:
            item_enter_state(p, 5, p->owner);
        }
        break;
    case 1:
        item_enter_state(p, 5, p->owner);
        break;
    case 2:
        if (--p->timer <= 0) {
            item_enter_state(p, 5, p->owner);
            player_sfx_play(p->owner, 110);
        } else if (p->timer == 3)
            player_sfx_play(p->owner, 110);
        break;
    case 3:
        if (--p->timer <= 0)
            item_enter_state(p, 5, p->owner);
        else if (p->timer % 3 != 0)
            break;
        player_sfx_play(p->owner, 111);
        break;
    case 4:
        if (--p->frame > 0)
            break;
        p->frame = 4;
        AIM(90.0f, 153.0f, player->rotation.y);
        if (p->timer != 1)
            effect_spark_launcher_spawn(player->id, &position, &player->rotation, 1);
        else
            effect_spark_launcher_alt_spawn(player->id, &position, &player->rotation, 1);
        if (--p->timer == 0)
            item_enter_state(p, 5, p->owner);
        break;
    }
    player->holder = p;
}

void item_owner_pulse_charge_states(Item *p)
{
    Player *player = &player_table[p->owner];
    Vec3 position;
    if (item_owner_grip_lost(p))
        goto cancel;
    switch (p->phase) {
    case 0:
        p->part->active = 1;
        p->part->position.x = 0.0f;
        p->part->position.y = 13.0f;
        p->part->position.z = 110.0f;
        p->part->scale.x = 0.2f;
        p->part->scale.y = 0.2f;
        p->part->scale.z = 0.2f;
        p->step = 0;
        p->frame = p->timer = 0;
        p->count = 0;
        player_sfx_play(p->owner, 71);
        p->phase++;
    case 1:
        if (item_animation_type_two_complete(p)) {
        cancel:
            item_enter_state(p, 6, p->owner);
            return;
        }
        p->part->rotation.z += 0x31c7;
        switch (p->step) {
        case 0:
            p->part->scale.x += 0.2f;
            p->part->scale.y += 0.2f;
            p->part->scale.z += 0.2f;
            if (++p->count >= 3) {
                p->step++;
                p->count = 0;
            }
            break;
        case 1:
            p->part->scale.x = 1.0f + 0.5f * math_sin_angle16(p->count * 30);
            p->part->scale.y = 1.0f + 0.5f * math_sin_angle16(p->count * 30);
            p->part->scale.z = 1.0f + 0.25f * math_sin_angle16(p->count * 15);
            if (++p->count >= 12)
                p->count = 0;
            break;
        }
        matrix_extract_translation_vec3(p->matrix, &position);
        position.x += 76.0f * (math_sin_angle16(player->rotation.y) * player->scale);
        position.y += 8.4f * player->scale;
        position.z += 76.0f * (math_cos_angle16(player->rotation.y) * player->scale);
        if (p->frame % 4 == 0)
            effect_spawn_projectile_pulse(&position, player->rotation.y, player->id,
                                          p->frame % 8 == 0);
        p->frame++;
    }
    player->holder = p;
}

void item_owner_debris_charge_states(Item *p)
{
    Player *player = &player_table[p->owner];
    Vec3 position;
    if (item_owner_grip_lost(p))
        goto cancel;
    switch (p->phase) {
    case 0:
        p->frame = 0;
        player_sfx_play(p->owner, 78);
        p->phase++;
    case 1:
        if (item_animation_type_two_complete(p)) {
        cancel:
            item_enter_state(p, 6, p->owner);
            return;
        }
        matrix_extract_translation_vec3(p->matrix, &position);
        position.x += 76.0f * (math_sin_angle16(player->rotation.y) * player->scale);
        position.y += 12.4f * player->scale;
        position.z += 76.0f * (math_cos_angle16(player->rotation.y) * player->scale);
        if (p->frame % 6 == 0)
            effect_debris_piece_spawn(&position, player->rotation.y, player->id,
                                      p->frame % 12 == 0);
        p->frame++;
    }
    player->holder = p;
}
