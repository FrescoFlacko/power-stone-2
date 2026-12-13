/* @unit 0c0f3398-0c0f3bb4 @fill 00 */
#include "ps2_math.h"
typedef struct {
    char pad[40];
} Model;
typedef Ang3s SpinAngles;
typedef struct {
    signed char slot;
    char pad1;
    signed char target, chase;
    char pad04[4];
    short hit_timer;
    char pad0a;
    signed char cue_timer;
} ModeWork;
typedef struct Object {
    signed char active, player;
    signed char kind, id;
    union {
        void (*callback)(struct Object *);
        int active_flag;
    } live;
    int reserved08;
    int reserved0c;
    struct Object *owner;
    signed char state;
    signed char mode;
    signed char substate, step;
    char pad18;
    unsigned char choice;
    char pad1a[6];
    short timer;
    char pad22[6];
    Vec3 position;
    int rotation[3];
    Vec3 scale;
    Vec3 velocity, acceleration;
    char pad64[0xa4 - 0x64];
    char *anchor;
    char pada8;
    unsigned char draw_kind;
    char padaa[2];
    unsigned short flags;
    char padae[6];
    float red, green, blue;
    char padc0[4];
    Model *models[24];
    char pad124;
    unsigned char guarding;
    char pad126[4];
    SpinAngles spin;
    char pad130[2];
    signed char hit;
    char pad133;
    signed char parent_action;
    signed char cue;
    char pad136[0x160 - 0x136];
    float health;
    char pad164[0x41c - 0x164];
    ModeWork work;
} Object;

typedef struct {
    signed char value;
    char pad[51];
} PlacementValue;
extern PlacementValue item_definition_alt_anims[], item_definition_variant_anims[];
extern void (*const stage_item_owner_slot_handlers[])(Object *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void effect_spawn_path_tracking_shot(int, const Vec3 *, const int *, int);
extern void effect_spawn_reverse_hit_projectile(int, Vec3 *, int *);
extern void effect_spark_launcher_spawn(int, Vec3 *, int *, int);
extern void effect_spawn_flash_scale_fade(int, Vec3 *, int *);
extern void effect_oppose_direction_spawn(int, Vec3 *, int *);
extern void effect_spawn_owner_pair(Object *, Vec3 *, int *);
extern void effect_spawn_masked_projectile(int, Vec3 *, int *);
extern void effect_spin_launch_alt_spawn_series(int, Vec3 *, int *);
extern void effect_spin_launch_spawn_series(int, Vec3 *, int *);
extern void projectile_volley_spawn(Object *, Vec3 *, int *, int);
extern void effect_spawn_masked_pair_by_kind(int, Vec3 *, int *, int);
extern void player_sfx_play(int, int);
extern int item_apply_model_and_clear_masks(Object *, signed char);
extern void actor_remap_variant_animation(Object *, unsigned char);
extern void object_destroy_and_unlink(Object *);
extern void item_reset_parts_visibility(Object *);

#define OFFSET_POSITION(radius, height)                          \
    pos = o->owner->position;                                    \
    pos.x += math_sin_angle16(o->owner->rotation[1]) * (radius); \
    pos.y += (height);                                           \
    pos.z += math_cos_angle16(o->owner->rotation[1]) * (radius)

void stage_item_fire_owner_slot_effect(Object *o)
{
    Vec3 pos;
    switch (o->substate) {
    case 0:
        ++o->substate;
        switch ((unsigned char)o->work.slot) {
        case 1:
            o->timer = 10;
            break;
        case 2:
            o->timer = 18;
            break;
        case 13:
            o->timer = 10;
            break;
        case 28:
            o->timer = 10;
            break;
        case 34:
            o->timer = 10;
            break;
        case 40:
            o->timer = 10;
            break;
        case 51:
            o->timer = 10;
            break;
        case 52:
            o->timer = 10;
            break;
        case 56:
        case 57:
        case 58:
        case 59:
        case 60:
        case 61:
            o->timer = 20;
            break;
        default:
            o->timer = 10;
            break;
        }
    case 1:
        if (--o->timer <= 0)
            ++o->substate;
        goto done;
    case 2:
        ++o->substate;
        switch ((unsigned char)o->work.slot) {
        case 1:
            OFFSET_POSITION(100.0f, 156.0f);
            effect_spawn_path_tracking_shot(o->player, &pos, o->owner->rotation, 0);
            player_sfx_play(o->player, 64);
            break;
        case 2:
            OFFSET_POSITION(100.0f, 160.0f);
            effect_spawn_reverse_hit_projectile(o->player, &pos, o->owner->rotation);
            player_sfx_play(o->player, 65);
            break;
        case 13:
            OFFSET_POSITION(90.0f, 153.0f);
            effect_spark_launcher_spawn(o->owner->player, &pos, o->owner->rotation, 1);
            effect_spawn_flash_scale_fade(o->owner->player, &pos, o->owner->rotation);
            player_sfx_play(o->player, 69);
            break;
        case 28:
            OFFSET_POSITION(100.0f, 157.0f);
            effect_oppose_direction_spawn(o->player, &pos, o->owner->rotation);
            player_sfx_play(o->player, 116);
            break;
        case 34:
            OFFSET_POSITION(100.0f, 160.0f);
            effect_spawn_owner_pair(o, &pos, o->owner->rotation);
            player_sfx_play(o->player, 65);
            break;
        case 40:
            OFFSET_POSITION(150.0f, 160.0f);
            effect_spawn_masked_projectile(o->player, &pos, o->owner->rotation);
            player_sfx_play(o->player, 90);
            break;
        case 51:
            OFFSET_POSITION(15.0f, 123.0f);
            effect_spin_launch_alt_spawn_series(o->player, &pos, o->owner->rotation);
            player_sfx_play(o->player, 110);
            break;
        case 52:
            OFFSET_POSITION(15.0f, 123.0f);
            effect_spin_launch_spawn_series(o->player, &pos, o->owner->rotation);
            player_sfx_play(o->player, 111);
            break;
        case 56:
            OFFSET_POSITION(100.0f, 160.0f);
            projectile_volley_spawn(o, &pos, o->owner->rotation, (unsigned char)o->work.slot - 56);
            player_sfx_play(o->player, 115);
            break;
        case 57:
            OFFSET_POSITION(100.0f, 160.0f);
            projectile_volley_spawn(o, &pos, o->owner->rotation, (unsigned char)o->work.slot - 56);
            player_sfx_play(o->player, 102);
            break;
        case 58:
            OFFSET_POSITION(100.0f, 160.0f);
            projectile_volley_spawn(o, &pos, o->owner->rotation, (unsigned char)o->work.slot - 56);
            player_sfx_play(o->player, 117);
            break;
        case 59:
            OFFSET_POSITION(100.0f, 160.0f);
            effect_spawn_masked_pair_by_kind(o->player, &pos, o->owner->rotation, 0);
            player_sfx_play(o->player, 102);
            break;
        case 60:
            OFFSET_POSITION(100.0f, 160.0f);
            effect_spawn_masked_pair_by_kind(o->player, &pos, o->owner->rotation, 1);
            player_sfx_play(o->player, 102);
            break;
        case 61:
            OFFSET_POSITION(100.0f, 160.0f);
            effect_spawn_masked_pair_by_kind(o->player, &pos, o->owner->rotation, 2);
            player_sfx_play(o->player, 102);
            break;
        }
        break;
    }
    if (o->owner->state != 1 || o->owner->mode != 5) {
        o->mode = 0;
        o->substate = 0;
    }
done:;
}
#undef OFFSET_POSITION

void stage_item_apply_owner_action_model(Object *o)
{
    Object *owner = o->owner;
    signed char cue;
    switch (o->substate) {
    case 0:
        if (owner->parent_action && owner->parent_action != 1) {
            item_apply_model_and_clear_masks(
                o, item_definition_alt_anims[(unsigned char)o->work.slot].value);
            o->spin.x = ~(1 << o->player);
            actor_remap_variant_animation(
                o, item_definition_variant_anims[(unsigned char)o->work.slot].value);
            ++o->substate;
        }
        break;
    case 1:
        if (!owner->parent_action) {
            o->guarding = 0;
            o->mode = 0;
            o->substate = 0;
        }
        break;
    }
}

void stage_item_owner_mode_update(Object *o)
{
    Object *owner = o->owner;
    switch (o->state) {
    case 0:
        ++o->state;
        o->pada8 = 1;
    case 1:
        if (owner->state > 1 || !owner->live.active_flag) {
            object_destroy_and_unlink(o);
            return;
        }
        switch (o->mode) {
        case 0:
            ++o->mode;
            item_reset_parts_visibility(o);
        case 1:
            if (owner->state == 1 && owner->mode == 5) {
                ++o->mode;
                o->substate = 0;
                o->step = 0;
            }
            break;
        case 2:
            stage_item_owner_slot_handlers[(unsigned char)o->work.slot](o);
            return;
        }
        return;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}
