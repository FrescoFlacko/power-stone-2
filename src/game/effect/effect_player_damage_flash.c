/* @unit 0c14bb54-0c14bd7c @fill 00 */
#include "ps2_actor.h"
extern char effect_damage_flash_collision_config[];
typedef struct {
    char reserved0[6];
    short flags;
    char reserved8[16];
    float scale, fade, blend;
    char reserved36[108];
} MaskPart;

typedef struct MaskEffect MaskEffect;
typedef struct {
    char reserved[40];
    char position[12];
} MaskAnchor;
struct MaskEffect {
    signed char tag, player;
    char reserved2[2];
    void (*callback)(MaskEffect *);
    char reserved8[8];
    MaskEffect *owner;
    signed char state;
    char reserved21[17];
    signed char visible;
    char reserved39[25];
    float scale_x, scale_y, scale_z;
    char reserved76[88];
    void *attachment;
    signed char render, priority;
    char reserved170[2];
    short flags;
    char reserved174[38];
    MaskAnchor *anchor;
    char reserved216[80];
    short include, exclude[2], complement;
    signed char flash_time, reserved305, flash_pending;
    char reserved307[45];
    float health;
    char reserved356[696];
    float saved_health;
    char reserved1056[0x3714 - 1056];
    signed char flash_enabled;
};

extern MaskEffect *object_create_with_initializer(int, int, int);
extern void collision_body_config_copy(MaskEffect *, const void *);
extern void boss_reserve_init_for_axis(MaskEffect *, int);
extern float boss_damage_meter_apply_hit(MaskEffect *, int, float);
extern GamePlayer player_table[];
#define player_table ((char *)player_table) /* this unit's view */
void effect_damage_flash_wait_owner(MaskEffect *);

void effect_damage_flash_set_part(MaskPart *part, int enabled)
{
    if (enabled) {
        part->flags |= 0x200;
        part->scale = 1.0f;
        part->fade = part->blend = 0.3f;
    } else {
        part->flags &= 0xfdff;
    }
}

void effect_damage_flash_set_player_parts(register MaskEffect *effect, register int enabled)
{
    effect_damage_flash_set_part(
        (MaskPart *)(player_table + (short)effect->player * (short)0x3938 + 0x2628), enabled);
    effect_damage_flash_set_part(
        (MaskPart *)(&(
            (char(*)[0x90])(player_table + (short)effect->player * (short)0x3938 + 0x2628))[1][0]),
        enabled);
    effect_damage_flash_set_part(
        *(MaskPart **)(player_table + (short)effect->player * (short)0x3938 + 0x10c), enabled);
}

void effect_damage_flash_tick(MaskEffect *effect)
{
    float *saved = &effect->saved_health;
    if (effect->flash_pending) {
        float damage;
        effect->flash_pending = 0;
        damage = boss_damage_meter_apply_hit(effect, 1, *saved - effect->health);
        boss_reserve_init_for_axis(effect, 1);
        *saved = effect->health;
        if (damage > 0.0f)
            effect->flash_time = 10;
        else
            effect->flash_time = 0;
    }
    if (effect->flash_time > 0) {
        effect_damage_flash_set_player_parts(effect, 1);
        --effect->flash_time;
    } else {
        effect_damage_flash_set_player_parts(effect, 0);
    }
}

void effect_damage_flash_spawn(MaskEffect *owner)
{
    MaskEffect *effect;
    if ((effect = object_create_with_initializer(2, 0, 0)) != 0) {
        effect->callback = effect_damage_flash_wait_owner;
        effect->player = owner->player;
        effect->flags = 15;
        effect->priority = 0;
        effect->owner = owner;
        effect->scale_x = effect->scale_y = effect->scale_z = 1.0f;
        collision_body_config_copy(effect, (const void *)effect_damage_flash_collision_config);
        effect->include = 1 << effect->player;
        {
            short *exclude = effect->exclude;
            *exclude = ~(1 << effect->player) & *exclude;
        }
        {
            short *exclude = effect->exclude + 1;
            *exclude = ~(1 << effect->player) & *exclude;
        }
        effect->complement = ~(1 << effect->player);
        boss_reserve_init_for_axis(effect, 1);
        {
            float *saved = &effect->saved_health;
            *saved = effect->health;
        }
    }
}

void effect_damage_flash_wait_owner(MaskEffect *effect)
{
    switch (effect->state) {
    case 0:
        if (!effect->owner->flash_enabled)
            return;
        ++effect->state;
        effect->visible = 1;
        effect->attachment = effect->owner->anchor->position;
    case 1:
        effect_damage_flash_tick(effect);
        break;
    }
}
