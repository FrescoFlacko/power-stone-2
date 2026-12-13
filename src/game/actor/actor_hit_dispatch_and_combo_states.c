/* @unit 0c0733b0-0c076c3c @fill 00 -extra=a=400 */
#include "ps2_item_tables.h"
#include "ps2_math.h"
#include "ps2_render.h"
/* unified declarations */
extern void actor_held_release_tick();
extern void actor_hit_step_knockback_velocity();
extern void actor_hit_compute_launch_velocity();
extern int actor_hit_recovery_input_mask();
extern int actor_hit_enter_tech_recovery();
extern int actor_hit_try_tech_recovery();
extern void actor_hit_reaction_dispatch();
extern void actor_hit_resolve_reaction_mode();
extern void actor_hit_reaction_enter();
extern void actor_hit_reaction_tick();
extern void actor_attack_combo_start_anim();
extern void actor_attack_combo_advance_tick();
extern void actor_attack_combo_recover_tick();
extern void actor_attack_combo_hold_wait_tick();
extern void actor_attack_combo_dispatch();
extern void actor_attack_combo_start();
extern int actor_landing_check();
extern void actor_spawn_heavy_landing_effect();
extern void effect_spawn_pop_shrink();
extern int collision_regions_heading_wall_probe(void *, float, int, int, int *);
extern void player_env_cue_play_fixed5();
extern void effect_spawn_growing_burst();
extern void camera_slot_start_shake();
extern void effect_marker_spawn();
extern void actor_end_launch_form();
extern float math_signed_sqrt();
extern void actor_bounce_land_impact();
extern void actor_landing_enter_snap();
extern void anim_apply_root_motion_delta();
extern float boss_hit_resolve_and_damage();
extern float difficulty_scale_hit_damage(void *, signed char, float);
extern float math_cos_angle16();
extern float math_sin_angle16();
extern int round_is_active_stage_three();
extern int actor_heading_to_target();
extern int actor_kind_column_lookup();
extern int actor_add_score_meter();
extern int actor_anim_total_length();
extern int collision_body_rising();
extern int item_spawn_by_type();
extern int math_atan_angle16(float);
extern int rand();
extern int vec_heading_toward();
extern unsigned char anim_channels_update_playback();
extern void camera_all_slots_start_shake();
extern void item_toss_spawn_reward_table();
extern void vector3_add_in_place();
extern void actor_hit_dispatch_noop();
extern void actor_linked_hit_spawn();
extern void actor_release_held_item_flagged();
extern void actor_release_held_stones();
extern void actor_set_action();
extern void actor_set_animation_pair();
extern void actor_start_recoil_slide();
extern void audio_play_default_effect();
extern void difficulty_rank_player_minus_eight();
extern void difficulty_rank_player_plus_eight();
extern void effect_bone_shard_emitter_create();
extern void effect_particle_burst_at_transform();
extern void effect_particle_burst_spawn();
extern void effect_spawn_random_scale_models();
extern void effect_spawn_status_aura();
extern void hit_tick_actor_linked();
extern void item_effect_slot_start();
extern void matrix_extract_origin_thunk();
extern void matrix_load_extension_identity();
extern void matrix_rotate_x_axis();
extern void matrix_rotate_xz_by_angle();
extern void matrix_transform_direction();
extern void player_audio_play_ko_and_voice();
extern void player_restore_display_state();
extern void player_sfx_play();
extern void player_sfx_play_mapped();
extern void player_sfx_play_mapped_at();
extern void player_voice_play();
extern void vib_actor_start_pattern();
extern void vib_actor_start_pattern_ungated();
/* ==== section 1: actor_hit_dispatch_and_status.c ==== */
#define ActorCommand s1_ActorCommand
#define ActorHitLevel s1_ActorHitLevel
#define ActorHitPlacement s1_ActorHitPlacement
#define ActorReciprocal s1_ActorReciprocal
#define ActorVariant s1_ActorVariant
#define ActorVariantFlag s1_ActorVariantFlag
#define Actor_ref1 s1_Actor_ref1
#define Actor_ref2 s1_Actor_ref2
#define CommandOwner s1_CommandOwner
#define HitCommandRow s1_HitCommandRow
#define HitDispatchActor s1_HitDispatchActor
#define HitEmitter s1_HitEmitter
#define HitLevel s1_HitLevel
#define Hit_ref20 s1_Hit_ref20
#define Hit_ref21 s1_Hit_ref21
#define ImpactActor s1_ImpactActor
#define ImpactCommand s1_ImpactCommand
#define ImpactPoints s1_ImpactPoints
#define Modifier s1_Modifier
#define PlayerCommandState s1_PlayerCommandState
#define Player_ref20 s1_Player_ref20
#define Player_ref21 s1_Player_ref21
#define ScoreActor s1_ScoreActor
#define SoundCommand s1_SoundCommand
#define World s1_World
#define angles s1_angles
typedef struct {
    char pad0[13];
    signed char sound;
    char pad14;
    unsigned char transition;
} SoundCommand;
typedef struct {
    signed char form, player;
    char pad2[0x14 - 2];
    signed char phase;
    char pad15[0x26 - 0x15];
    signed char trigger;
    char pad27[0x34 - 0x27];
    int pitch, yaw, roll;
    char pad40[0x414 - 0x40];
    SoundCommand *command;
    char pad418[0x3721 - 0x418];
    signed char action;
} Actor_ref1;
typedef struct Actor_ref2 Actor_ref2;
struct Actor_ref2 {
    signed char active, player, type;
    char pad3[17];
    signed char mode, phase, step, substep, state, flag;
    char pad1a[14];
    Vec3 position;
    int pitch, heading;
    char pad3c[0x12e - 0x3c];
    short command;
    char pad130[0x160 - 0x130];
    float energy;
    char pad164[0x418 - 0x164];
    char *command_data;
    char pad41c[0x3714 - 0x41c];
    signed char eligible, mask, previous_mask;
    char pad3717[2];
    signed char side;
    char pad371a[0x3739 - 0x371a];
    signed char difficulty, previous_difficulty;
    char pad373b[4];
    signed char target_player, target_slot;
    char pad3741[10];
    signed char armed;
    char pad374c[0x3770 - 0x374c];
    Actor_ref2 *target, *linked;
    char pad3778[0x3830 - 0x3778];
    unsigned short saved_command;
    char pad3832[0x3938 - 0x3832];
};
typedef struct {
    signed char code;
    char pad1[6];
    unsigned char action;
    char pad8[2];
    signed char flags, parameter, direction;
    char pad13[5];
    unsigned char condition;
} ActorCommand;

typedef struct {
    signed char tag, player;
    char pad2[2];
    void (*update)();
    char pad8[20];
    short timer;
    char pad1e[10];
    Vec3 position;
    struct {
        int x, y, z;
    } angles;
} CommandOwner;

typedef struct {
    char pad0[1];
    signed char player;
    char pad2[18];
    signed char phase;
    signed char subphase;
    signed char state;
    signed char mode;
    signed char step;
    signed char variant;
    char pad1a[0x28 - 0x1a];
    Vec3 position;
    char pad34[0x160 - 0x34];
    float height;
    char pad164[692];
    ActorCommand *command;
    char pad41c[13049];
    signed char action;
    signed char previous_action;
    char pad3717[34];
    signed char command_code;
    signed char previous_command;
    char pad373b[1];
    signed char parameter;
    signed char direction;
    signed char flags;
    signed char target_player;
    signed char target_part;
    char pad3741[2];
    signed char impact;
    char pad3744[14];
    signed char reset;
    char pad3753[33];
    CommandOwner *owner;
    char pad3778[178];
    short count;
    char pad382c[18];
    short timer;
    char pad3840[36];
    int angle;
    char pad3868[120];
    float threshold;
    signed char frames;
} PlayerCommandState;
typedef struct {
    char pad0[2];
    short damage;
    char pad4[5];
    unsigned char stun;
    char pad10[4];
    unsigned char pose;
    char pad15[3];
    unsigned char flags;
    unsigned char modifier;
} Hit_ref20;
typedef struct {
    char pad0[0x160];
    float health;
    char pad164[0x418 - 0x164];
    Hit_ref20 *hit;
    char pad41c[0x371d - 0x41c];
    signed char mode;
    char pad371e[0x373f - 0x371e];
    signed char attacker;
    char pad3740;
    unsigned char pose;
    char pad3742[0x3757 - 0x3742];
    unsigned char guard;
    char pad3758[0x37bc - 0x3758];
    float stun;
    char pad37c0[0x3838 - 0x37c0];
    short hitstop;
    char pad383a[4];
    short guarding;
    short revive;
    char pad3842[0x3938 - 0x3842];
} Player_ref20;
typedef struct {
    char pad0[0x44];
    signed char paused;
    char pad45[0x166 - 0x45];
    signed char rule;
    char pad167[4];
    signed char team;
} World;
typedef struct {
    float multiplier;
    char pad4[24];
} Modifier;
typedef struct {
    char pad0[6];
    unsigned char kind;
    char pad7[7];
    unsigned char effect;
} Hit_ref21;
typedef struct Player_ref21 Player_ref21;
struct Player_ref21 {
    signed char active, id;
    char pad2[28];
    short timer1e;
    char pad20[24];
    int rotation_y;
    char pad3c[0x418 - 0x3c];
    Hit_ref21 *hit;
    char pad41c[0x3716 - 0x41c];
    signed char action;
    char pad3717[9];
    unsigned char muted;
    char pad3721[25];
    signed char move;
    unsigned char sector;
    char pad373c;
    signed char facing;
    char pad373e[5];
    unsigned char effect;
    char pad3744[20];
    signed char mode;
    char pad3759[27];
    Player_ref21 *owner;
    char pad3778[0x382a - 0x3778];
    short effect_time;
    char pad382c[0x3864 - 0x382c];
    int target_angle;
    char pad3868[0x3938 - 0x3868];
};
typedef struct {
    char pad[20];
    signed char phase, subphase;
    char gap[0x3739 - 22];
    signed char variant;
} ActorVariant;
typedef struct {
    signed char active;
    char pad[3];
} ActorVariantFlag;
extern ActorVariantFlag actor_variant_hit_window_flags[];
extern char anim_command_banks[];
extern char player_table_positions[];
extern char player_table_yaw[];
extern char *anim_command_bank_common[];
extern char item_definition_entry101[];
typedef struct {
    char *rows[1];
} HitRowTable;
extern char *player_hit_row_tables[];
#define player_hit_row_tables ((HitRowTable *)player_hit_row_tables) /* this unit's view */
extern Actor_ref2 player_table[];
typedef struct {
    char pad[17];
    unsigned char level;
} HitLevel;
typedef struct {
    char pad[0x160];
    float health;
    char gap[0x418 - 0x164];
    HitLevel *hit;
} ActorHitLevel;
extern World game_state[];
extern Modifier item_kind_hit_multipliers[];
extern int player_hit_voice_sounds[];
typedef struct HitDispatchActor HitDispatchActor;
struct HitDispatchActor {
    signed char tag, player, kind;
    char pad3[0x130 - 3];
    signed char riding;
    char pad131[0x160 - 0x131];
    float health;
    char pad164[0x418 - 0x164];
    unsigned char *hit_418;
    char pad41c[0x3714 - 0x41c];
    signed char active_3714;
    char pad3715[4];
    signed char team;
    char pad371a[0x3739 - 0x371a];
    signed char difficulty;
    char pad373a[5];
    signed char target_373f;
    char pad3740[3];
    unsigned char subtype;
    char pad3744[0x3770 - 0x3744];
    HitDispatchActor *partner, *target_3774;
    char pad3778[0x382a - 0x3778];
    short valid;
    char pad382c[0x3938 - 0x382c];
};
typedef struct {
    unsigned char bytes[18], flags, tail;
} HitCommandRow;

typedef struct {
    char pad0[2];
    short damage;
    unsigned char riding;
    char pad5[2];
    unsigned char action;
    char pad8[12];
} ImpactCommand;
typedef struct {
    signed char tag, player, kind;
    char pad3[0x4c - 3];
    Vec3 velocity;
    char pad58[0x130 - 0x58];
    signed char riding, hit;
    char pad132[2];
    signed char held_134;
    char pad135[0x160 - 0x135];
    float health;
    char pad164[0x414 - 0x164];
    ImpactCommand *frames_414, *hit_418;
    char pad41c[0x3719 - 0x41c];
    signed char team;
    char pad371a[7];
    unsigned char grab_kind;
    char pad3722[0x373f - 0x3722];
    signed char target_373f;
    char pad3740[0x3758 - 0x3740];
    unsigned char mode_3758;
    char pad3759[0x3774 - 0x3759];
    char *target_3774;
    char pad3778[0x383e - 0x3778];
    short pending;
    char pad3840[0x3938 - 0x3840];
} ImpactActor;

typedef struct ActorReciprocal ActorReciprocal;
struct ActorReciprocal {
    char pad[0x3715];
    signed char phase;
    char gap[0x3770 - 0x3716];
    ActorReciprocal *partner;
};
void actor_clear_reciprocal_partner(ActorReciprocal *actor);
void actor_hit_start_vibration(ActorHitLevel *actor);
void actor_hit_award_attacker_score(int actor_raw);
int actor_variant_hit_window_open(int a4);
typedef struct {
    char pad[16];
    unsigned char emitter;
} HitEmitter;
typedef struct {
    char pad[1];
    signed char player;
    char gap[38];
    Vec3 position;
    char body_gap[0x418 - 52];
    HitEmitter *hit;
} ActorHitPlacement;
typedef struct {
    Vec3 base;
    Vec3 raised;
} ImpactPoints;
extern char player_table_node2[];
void actor_hit_spawn_emitter_effect(ActorHitPlacement *actor, int use_player);
void actor_hit_apply_partner_by_index(HitDispatchActor *actor, int index);
void actor_hit_apply_partner_row(HitDispatchActor *actor, unsigned char *hit);
void actor_hit_launch_partner_by_index(HitDispatchActor *actor, int index);
void actor_hit_ko_self_by_index(HitDispatchActor *actor, int index);
void actor_hit_apply_self_by_index(HitDispatchActor *actor, int index);
void actor_linked_strike_init(Actor_ref2 *actor);
void actor_linked_strike_notify_opponents(Actor_ref2 *actor);
void actor_attack_hit_feedback(Actor_ref1 *source, Actor_ref1 *player, int effect);
void actor_hit_dispatch_or_damage(ImpactActor *, ImpactActor *);
int actor_velocity_heading_angle16(ImpactActor *);
void actor_hit_enter_command_state(PlayerCommandState *);
void actor_hit_apply_source_impact(char *source, char *object);
void player_hit_apply_suppressed_damage(int unused, int player, unsigned char *hit);
void player_hit_apply_row_with_command(HitDispatchActor *source, signed char player,
                                       unsigned char *hit);
void player_hit_apply_row_damage_only(HitDispatchActor *source, signed char player,
                                      unsigned char *hit);
void player_hit_reenter_command_state(HitDispatchActor *source, signed char player);
void actor_clear_valid_unless_subtype32(HitDispatchActor *actor);
void player_apply_hit_status(Player_ref21 *p, unsigned char flags);
void player_hit_feedback(Player_ref21 *p);
void player_owner_sector_update(Player_ref21 *p);
int player_apply_hit_damage(Player_ref20 *p, int suppress);

void actor_clear_reciprocal_partner(ActorReciprocal *actor)
{
    if (actor->phase == 34) {
        if (actor->partner) {
            if (actor->partner->partner == actor)
                actor->partner->partner = 0;
        }
    }
}

void actor_hit_start_vibration(ActorHitLevel *actor)
{
    if (actor->hit != 0) {
        int level = actor->hit->level & 0xf0;
        if (level != 0xf0) {
            level >>= 4;
            if (actor->health > 0.0f)
                vib_actor_start_pattern(actor, level);
            else
                vib_actor_start_pattern_ungated(actor, 10);
        }
    }
}

void actor_hit_award_attacker_score(int actor_raw)
{
    typedef struct {
        char pad[0x373f];
        signed char attacker;
    } ScoreActor;
    ScoreActor *actor = (ScoreActor *)actor_raw;
    actor_add_score_meter(actor->attacker, 1);
}

int actor_variant_hit_window_open(int actor_raw)
{
    ActorVariant *actor = (ActorVariant *)actor_raw;
    if (((actor->phase == 1) && (actor->subphase == 1)) &&
        actor_variant_hit_window_flags[actor->variant].active)
        return 1;
    return 0;
}

void actor_hit_dispatch_noop(void)
{
}

void actor_hit_spawn_emitter_effect(ActorHitPlacement *actor, int use_player)
{
    Vec3 raised;
    Vec3 base;
    float height = 100.0f;
    register HitEmitter *item;
    char *items;
    if (use_player) {
        matrix_extract_origin_thunk(
            (*((char **)(player_table_node2 + (((short)actor->player) * ((short)0x3938))))) + 40,
            &base);
        raised.x = base.x;
        raised.y = base.y + height;
        raised.z = base.z;
    } else {
        raised.x = actor->position.x;
        raised.y = actor->position.y + height;
        raised.z = actor->position.z;
    }
    switch (actor->hit->emitter) {
    case 0:
    case 255:
        break;
    default:
        item_toss_spawn_reward_table(actor, actor->hit->emitter, &raised);
        break;
    }
    item = actor->hit;
    items = *((char **)anim_command_bank_common);
    if ((((char *)item) == (items + (20 * ((unsigned char)item_definition_entry101[14])))) ||
        (((char *)item) == (items + (20 * ((unsigned char)item_definition_entry101[15]))))) {
        matrix_extract_origin_thunk(
            (*((char **)(player_table_node2 + (((short)actor->player) * ((short)0x3938))))) + 40,
            &base);
        if ((rand() % 100) < 66)
            item_spawn_by_type(16, 0, 0, &base, -1);
    }
}

void actor_hit_apply_partner_by_index(HitDispatchActor *actor, int index)
{
    actor->partner->target_3774 = actor;
    index = (unsigned char)index;
    actor->partner->hit_418 = ((unsigned char **)anim_command_banks)[actor->kind] + 20 * index;
    player_apply_hit_damage((Player_ref20 *)actor->partner, 0);
    {
        HitDispatchActor *partner = actor->partner;
        partner->difficulty = partner->hit_418[0];
    }
    actor_hit_spawn_emitter_effect((ActorHitPlacement *)actor->partner, 1);
    actor_held_release_tick((int)actor->partner);
    actor_hit_start_vibration((ActorHitLevel *)actor->partner);
}

void actor_hit_apply_partner_row(HitDispatchActor *actor, unsigned char *hit)
{
    actor->partner->target_3774 = actor;
    actor->partner->hit_418 = hit;
    player_apply_hit_damage((Player_ref20 *)actor->partner, 0);
    {
        HitDispatchActor *partner = actor->partner;
        partner->difficulty = partner->hit_418[0];
    }
    actor_hit_spawn_emitter_effect((ActorHitPlacement *)actor->partner, 1);
    actor_held_release_tick((int)actor->partner);
    actor_hit_start_vibration((ActorHitLevel *)actor->partner);
}

void actor_hit_launch_partner_by_index(HitDispatchActor *actor, int index)
{
    HitDispatchActor *partner = actor->partner;
    index = (unsigned char)index;
    partner->hit_418 = ((unsigned char **)anim_command_banks)[actor->kind] + 20 * index;
    partner->target_3774 = actor;
    partner->target_373f = partner->target_3774->player;
    partner->riding = partner->hit_418[4];
    actor_hit_spawn_emitter_effect((ActorHitPlacement *)partner, 1);
    actor_hit_enter_command_state((PlayerCommandState *)partner);
}

void actor_hit_ko_self_by_index(HitDispatchActor *actor, int index)
{
    if (actor->active_3714 && actor->health > 0.0f) {
        actor->hit_418 =
            (unsigned char *)(player_hit_row_tables[0].rows[0] + 20 * (unsigned char)index);
        actor->target_3774 = actor;
        actor->target_373f = -1;
        actor->health = 0.0f;
        if (16 & ((HitCommandRow *)actor->hit_418)->flags)
            actor->health = 1.0f;
        if (!(actor->health > 0.0f))
            player_voice_play((int)actor, 17);
        actor_hit_enter_command_state((PlayerCommandState *)actor);
    }
}

void actor_hit_apply_self_by_index(HitDispatchActor *actor, int index)
{
    actor->hit_418 =
        (unsigned char *)(player_hit_row_tables[0].rows[0] + 20 * (unsigned char)index);
    actor->target_3774 = actor;
    actor->target_373f = -1;
    player_apply_hit_damage((Player_ref20 *)actor, 0);
    actor_hit_enter_command_state((PlayerCommandState *)actor);
}

void actor_linked_strike_init(Actor_ref2 *actor)
{
    int entering = 1;
    actor->mode = entering;
    actor->phase = entering;
    actor->step = actor->substep = actor->state = actor->flag = 0;
    actor->previous_mask = actor->mask;
    actor->mask = 32;
    actor->previous_difficulty = actor->difficulty;
    actor->difficulty = 16;
    actor->linked = actor->target;
    actor->target_player = actor->linked->player;
    actor->target_slot = actor->linked->player;
    actor->command_data = player_hit_row_tables[0].rows[0] + 60;
    actor->position.x = actor->linked->position.x;
    actor->position.y = actor->linked->position.y + 200.0f;
    actor->position.z = actor->linked->position.z;
    actor->heading = actor->linked->heading;
    actor->saved_command = actor->command ^ 15;
    actor->armed = 2;
    actor_linked_hit_spawn(actor, 0);
}

void actor_linked_strike_notify_opponents(Actor_ref2 *actor)
{
    int i;
    for (i = 0; i < 4; i++) {
        Actor_ref2 *opponent = &player_table[i];
        int type = opponent->type;
        if (type != 12) {
            if (type != 13) {
                if (opponent->eligible) {
                    if (opponent->energy > 0.0f) {
                        if (actor->player != i) {
                            if (actor->side != opponent->side && collision_body_rising(opponent))
                                actor_set_action(opponent, 17, 0);
                        }
                    }
                }
            }
        }
    }
}

void actor_attack_hit_feedback(Actor_ref1 *source, Actor_ref1 *player, int effect)
{
    int sound = source->command->sound;
    if ((unsigned char)sound != 99) {
        if (!player->form) {
            if ((unsigned char)player->action != 15 && (unsigned char)player->action != 37 &&
                (unsigned char)player->action != 63)
                effect_particle_burst_at_transform(effect, (char *)&player->pitch, player->player,
                                                   sound & 127);
        } else {
            effect_particle_burst_spawn(0, effect);
        }
    }
    if (!player->form) {
        if (player->phase == 1) {
            if (source->command->transition == 99)
                return;
            if (source->command->transition == 11) {
                player_sfx_play_mapped(player->player, 3);
                player_sfx_play_mapped(player->player, 11);
            } else
                player_sfx_play_mapped(player->player, source->command->transition);
        } else if (player->trigger)
            player_sfx_play_mapped(player->player, source->command->transition);
    } else if (player->trigger) {
        if (source->command->transition == 99)
            return;
        if (source->command->transition != 11) {
            player_sfx_play_mapped_at(player->player, source->command->transition, effect);
        } else {
            player_sfx_play_mapped_at(player->player, 3, effect);
            player_sfx_play_mapped_at(player->player, 11, effect);
        }
    } else {
        audio_play_default_effect(214);
    }
}

void actor_hit_dispatch_or_damage(ImpactActor *source, ImpactActor *player)
{
    float damage;
    int active;
    int rule;

    ImpactActor *players;
    if (!player->tag) {
        if (player->kind == 12)
            return;
        if (player->kind == 13)
            boss_hit_resolve_and_damage((char *)source, (char *)player);
        else
            actor_hit_apply_source_impact((char *)source, (char *)player);
        return;
    }

    player->hit_418 = source->frames_414;
    damage = (float)(*(ImpactCommand **)((char *)source + 0x414))->damage;
    active = game_state[0].team;
    if (active >= 0) {
        rule = game_state[0].rule;
        players = (ImpactActor *)player_table;
        if (rule == 1) {
            if (player->player == active) {
                if (source->frames_414 ==
                    &((ImpactCommand **)anim_command_banks)[players[source->player].kind][8])
                    damage = difficulty_scale_hit_damage((char *)&players[player->player],
                                                         (signed char)(source->kind & 3), damage);
                else
                    goto regular;
            }
        } else if (rule == 2 && game_state[0].paused == 1 && player->player == active) {
        regular:
            damage = difficulty_scale_hit_damage((char *)&players[player->player], source->player,
                                                 damage);
        }
    }
    player->health -= damage;
    if (player->health < 0.0f)
        player->health = 0.0f;
}

int actor_velocity_heading_angle16(ImpactActor *actor)
{
    unsigned int angle;
    if (actor->velocity.x == 0.0f)
        actor->velocity.x = 0.000001f;
    angle = 0xffff & math_atan_angle16(-actor->velocity.z / actor->velocity.x);
    if (actor->velocity.x < 0.0f)
        angle += 0x8000;
    angle += 0x4000;
    return (unsigned short)angle;
}

void actor_hit_enter_command_state(PlayerCommandState *t)
{
    Vec3 origin;
    t->parameter = t->command->parameter;
    t->direction = t->command->direction;
    t->flags = t->command->flags;
    if (t->direction == 64) {
        t->direction = 0;
        origin.x = origin.y = origin.z = 0.0f;
        t->angle = vec_heading_toward((char *)&t->position, (char *)&origin);
    } else if (t->direction == 65) {
        t->direction = 0;
        t->angle = vec_heading_toward((char *)&t->owner->position, (char *)&t->position);
    } else if (t->direction == 66) {
        t->direction = 0;
        t->angle = vec_heading_toward(((char *)player_table_positions) +
                                          ((short)t->target_player * (short)0x3938),
                                      (char *)&t->position);
    } else if ((t->direction & 0xc0) == 0xc0) {
        if (((ImpactActor *)t->owner)->player != -1)
            t->angle = *(int *)(player_table_yaw +
                                ((short)((ImpactActor *)t->owner)->player * (short)0x3938));
        else
            t->angle = t->owner->angles.y;
        t->direction += 64;
    } else if ((t->direction & 0x80) == 0x80) {
        t->direction = t->command->direction & 31;
        t->angle = 0;
    } else if (t->direction < 32) {
        t->angle = t->owner->angles.y;
    } else {
        t->angle = actor_velocity_heading_angle16((ImpactActor *)t->owner);
        t->direction -= 32;
    }
    t->target_part = -1;
    if (t->command->action == 4) {
        if (*t->owner->update == hit_tick_actor_linked)
            t->target_part = t->owner->timer;
    }
    if (!(t->command->condition & 32)) {
        if (t->height > 0.0f) {
            if (t->timer) {
                if (--t->frames > 0) {
                    if (t->height > t->threshold) {
                        actor_start_recoil_slide((char *)t);
                        player_sfx_play(t->player, 29);
                        return;
                    }
                }
                t->timer = 0;
                t->reset = 0;
                t->impact = 0;
                t->count = 0;
            }
        }
    }
    actor_clear_reciprocal_partner((ActorReciprocal *)t);
    t->previous_command = t->command_code;
    t->command_code = t->command->code;
    t->phase = 1;
    t->subphase = 0;
    t->state = t->mode = t->step = t->variant = 0;
    t->previous_action = t->action;
    t->action = 32;
}

void actor_hit_apply_source_impact(char *source_ptr, char *object_ptr)
{
    ImpactActor *source = (ImpactActor *)source_ptr;
    ImpactActor *object = (ImpactActor *)object_ptr;
    ImpactActor *players = (ImpactActor *)player_table;
    int action;
    if (source->held_134 == 0) {
        if (!source->tag)
            object->hit_418 =
                &((ImpactCommand **)anim_command_banks)[players[source->player].kind][1];
        else
            object->hit_418 = &((ImpactCommand **)anim_command_banks)[24][8];
    } else {
        object->hit_418 = source->frames_414;
    }
    object->target_3774 = (char *)source;
    if (object->target_3774 != 0)
        object->target_373f = ((ImpactActor *)object->target_3774)->player;
    else
        object->target_373f = -1;
    object->riding = source->riding = object->hit_418->riding;
    if (object->hit_418->action == 2) {
        players[((ImpactActor *)object->target_3774)->player].riding = object->hit_418->riding;
        players[((ImpactActor *)object->target_3774)->player].hit = source->hit;
    }
    action = (unsigned char)(signed char)object->grab_kind;
    if (action == 15 || action == 37 || action == 63) {
        actor_set_action((Actor_ref2 *)object, 36, 0);
        return;
    }
    if (!object->pending)
        actor_hit_spawn_emitter_effect((ActorHitPlacement *)object, 0);
    if (object->target_373f != -1) {
        if (object->team != players[object->target_373f].team)
            goto damage;
    } else {
    damage:
        player_apply_hit_damage((Player_ref20 *)object, 0);
    }
    actor_hit_enter_command_state((PlayerCommandState *)object);
    if (source->tag == 0)
        ++source->mode_3758;
}

void player_hit_apply_suppressed_damage(int unused, int player, unsigned char *hit)
{
    HitDispatchActor *actor = &((HitDispatchActor *)player_table)[player];
    actor->hit_418 = hit;
    player_apply_hit_damage((Player_ref20 *)actor, 1);
}

void player_hit_apply_row_with_command(HitDispatchActor *source, signed char player,
                                       unsigned char *hit)
{
    HitDispatchActor *players = (HitDispatchActor *)player_table;
    HitDispatchActor *actor = &players[player];
    if (actor->kind == 12 || actor->kind == 13)
        return;
    actor->hit_418 = hit;
    actor->target_3774 = source;
    if (actor->target_3774 != 0)
        actor->target_373f = actor->target_3774->player;
    else
        actor->target_373f = -1;
    actor->riding = actor->hit_418[4];
    if (actor->target_373f != -1) {
        if (actor->team != players[actor->target_373f].team)
            goto apply;
    } else {
    apply:
        player_apply_hit_damage((Player_ref20 *)actor, 0);
    }
    actor_hit_spawn_emitter_effect((ActorHitPlacement *)actor, 0);
    actor_hit_enter_command_state((PlayerCommandState *)actor);
}

void player_hit_apply_row_damage_only(HitDispatchActor *source, signed char player,
                                      unsigned char *hit)
{
    HitDispatchActor *players = (HitDispatchActor *)player_table;
    HitDispatchActor *actor = &players[player];
    if (actor->kind == 12 || actor->kind == 13)
        return;
    actor->hit_418 = hit;
    actor->target_3774 = source;
    if (actor->target_3774 != 0)
        actor->target_373f = actor->target_3774->player;
    else
        actor->target_373f = -1;
    if (actor->target_373f != -1) {
        if (actor->team != players[actor->target_373f].team)
            goto apply;
    } else {
    apply:
        player_apply_hit_damage((Player_ref20 *)actor, 0);
    }
    actor_hit_spawn_emitter_effect((ActorHitPlacement *)actor, 0);
}

void player_hit_reenter_command_state(HitDispatchActor *source, signed char player)
{
    HitDispatchActor *actor =
        (HitDispatchActor *)((char *)player_table + (short)player * (short)0x3938);
    actor->target_3774 = source;
    if (actor->target_3774 != 0)
        actor->target_373f = actor->target_3774->player;
    else
        actor->target_373f = -1;
    actor->riding = actor->hit_418[4];
    actor_hit_enter_command_state((PlayerCommandState *)actor);
    actor->difficulty = 1;
}

void actor_clear_valid_unless_subtype32(HitDispatchActor *actor)
{
    if (actor->subtype != 32)
        actor->valid = 0;
}

void player_apply_hit_status(Player_ref21 *p, unsigned char flags)
{
    flags &= 0xf0;
    switch (flags) {
    case 0x20:
        if (p->effect != flags)
            ;
        p->effect = flags;
        p->effect_time = 180;
        break;
    case 0x40:
        if (p->effect != flags)
            effect_spawn_random_scale_models(p);
        p->effect = flags;
        p->effect_time = 90;
        player_sfx_play(p->id, 34);
        break;
    case 0x60:
    case 0x10:
        if (p->effect != flags) {
            effect_spawn_status_aura(p);
            player_sfx_play(p->id, 33);
        }
        p->effect = flags;
        p->effect_time = 130;
        break;
    case 0x80:
        if (p->effect != flags)
            player_sfx_play(p->id, 45);
        p->effect = flags;
        p->effect_time = 180;
        p->timer1e = 0;
        effect_bone_shard_emitter_create(p);
        break;
    case 0xa0:
        if ((p->action == 32) &&
            ((((p->move == 35) || (p->move == 36)) || (p->move == 37)) || (p->move == 38)))
            break;
        if (p->effect != flags)
            player_sfx_play(p->id, 43);
        p->effect = flags;
        p->effect_time = 300;
        break;
    case 0xc0:
        p->effect = flags;
        p->effect_time = 300;
        break;
    case 0xe0:
        item_effect_slot_start(p, 62);
        break;
    case 0x30:
        item_effect_slot_start(p, 65);
        break;
    }
}

void player_hit_feedback(Player_ref21 *p)
{
    register Player_ref21 *players = (Player_ref21 *)player_table;
    unsigned char e;
    switch (p->hit->kind) {
    case 1:
        if (p->owner)
            if (p->owner->active == 0)
                if (p->owner->mode == 1)
                    if (players[p->owner->id].muted == 0)
                        audio_play_default_effect(175 + p->owner->id);
        break;
    case 7:
        if (players[p->id].muted == 0)
            audio_play_default_effect(player_hit_voice_sounds[rand() % 3] + p->id);
        break;
    }
    if ((e = p->hit->effect & 0xf0))
        player_apply_hit_status(p, e);
    else if (p->effect != 0xa0 || !p->effect_time)
        p->effect_time = 0;
}

void player_owner_sector_update(Player_ref21 *p)
{
    register int d;
    p->sector = 0;
    if (!p->owner)
        return;
    d = p->target_angle - ((int)((((float)p->facing) * 737280.0f) / 360.0f));
    d = (unsigned short)(d - p->rotation_y);
    if (d & 0x8000)
        d |= 0xffff0000;
    if ((d <= 0x1c71) && (d >= (-0x1c71)))
        p->sector = 1;
    if ((d <= 0x638e) && (d > 0x1c71))
        p->sector = 2;
    if ((d < (-0x1c71)) && (d >= (-0x638e)))
        p->sector = 3;
}

int player_apply_hit_damage(Player_ref20 *p, int suppress)
{
    float old, damage, m;
    unsigned char modifier;
    if (!(p->health > 0.0f))
        return;
    old = p->health;
    damage = (float)p->hit->damage;
    if (damage != 0.0f)
        damage = difficulty_scale_hit_damage((char *)(p), p->attacker, damage);
    if (game_state[0].rule == 2 && !game_state[0].paused && game_state[0].team == p->attacker)
        damage *= 0.6f;
    if (p->guarding && p->guard)
        damage *= 0.5f;
    modifier = p->hit->modifier;
    if (modifier && p->attacker != -1 &&
        actor_kind_column_lookup(&((Player_ref20 *)player_table)[p->attacker], modifier)) {
        m = item_kind_hit_multipliers[modifier].multiplier;
        if (3.0f > m)
            damage *= m;
    }
    if (!((p->health -= damage) > 0.0f)) {
        p->health = 0.0f;
        p->guarding = 0;
        p->guard = 0;
        if ((p->hit->flags & 16) || p->mode == 4) {
            if (p->revive == 9999)
                p->health = 1.0f;
        } else {
            p->health = 0.0f;
            if (!suppress) {
                if (p->revive == 9999) {
                    p->revive = 1200;
                    camera_all_slots_start_shake(2, 20, 256, 30, 0);
                }
            } else
                p->health = 1.0f;
        }
        if (!(p->health > 0.0f)) {
            if (p->attacker != -1) {
                actor_add_score_meter(p->attacker, 5);
                difficulty_rank_player_plus_eight(&((Player_ref20 *)player_table)[p->attacker]);
            }
            difficulty_rank_player_minus_eight(p);
        }
    } else {
        actor_hit_award_attacker_score((int)(p));
    }
    p->stun -= (float)p->hit->stun;
    if (p->stun < 0.0f)
        p->stun = 0.0f;
    p->pose = p->hit->pose & 7;
    p->hitstop = 90;
    if (!p->health && old)
        player_voice_play((int)(p), 17);
    return 0;
}
#undef ActorCommand
#undef ActorHitLevel
#undef ActorHitPlacement
#undef ActorReciprocal
#undef ActorVariant
#undef ActorVariantFlag
#undef Actor_ref1
#undef Actor_ref2
#undef CommandOwner
#undef HitCommandRow
#undef HitDispatchActor
#undef HitEmitter
#undef HitLevel
#undef Hit_ref20
#undef Hit_ref21
#undef ImpactActor
#undef ImpactCommand
#undef ImpactPoints
#undef Modifier
#undef PlayerCommandState
#undef Player_ref20
#undef Player_ref21
#undef ScoreActor
#undef SoundCommand
#undef World
#undef angles
/* ==== section 2: _sA.c ==== */
#define Fighter s2_Fighter
#define Info s2_Info
#define Node s2_Node
#define StateFlag s2_StateFlag
typedef ModelBlend Node;
typedef struct {
    unsigned char kind;
    char pad1[16];
    unsigned char flags17, flags18;
} Info;
typedef struct {
    signed char active;
    char pad[3];
} StateFlag;
typedef struct Fighter Fighter;
struct Fighter {
    signed char form, player, state;
    char pad03[0x15 - 0x03];
    signed char step, sub, b17, b18, b19;
    char pad1a[2];
    short timer, timer2, count, frame;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale, velocity, acceleration;
    char pad64[0xa8 - 0x64];
    signed char visible;
    char pada9[0x118 - 0xa9];
    Node *nodes[2];
    char pad120[0x130 - 0x120];
    signed char cooldown;
    signed char hit;
    char pad132[0x160 - 0x132];
    float hp;
    char pad164[4];
    float floor;
    char pad16c[0x418 - 0x16c];
    Info *info;
    char pad41c[0x430 - 0x41c];
    unsigned short control;
    char pad432[0x445 - 0x432];
    signed char show0, show1, show2;
    char pad448[0x3715 - 0x448];
    signed char stance, kind;
    char pad3717[0x371c - 0x3717];
    signed char holding, guard;
    char pad371e[3];
    signed char item;
    char pad3722[4];
    signed char b3726;
    char pad3727[0x3739 - 0x3727];
    signed char mode, prev_mode, row, tilt, angle, anim;
    signed char owner;
    char pad3740;
    signed char reaction, locked;
    unsigned char hit_type;
    char pad3744[0x3751 - 0x3744];
    signed char stun;
    char pad3752[0x3774 - 0x3752];
    Fighter *target;
    char pad3778[0x378c - 0x3778];
    float size;
    char pad3790[0x37bc - 0x3790];
    float charge;
    char pad37c0[0x3822 - 0x37c0];
    short guard_timer;
    char pad3824[6];
    short hold_timer;
    char pad382c[0x3850 - 0x382c];
    int facing;
    char pad3854[0x3864 - 0x3854];
    int base_facing;
    char pad3868[0x3938 - 0x3868];
};
extern float *anim_step_distance_tables[];
extern float actor_hit_launch_heights[];
extern StateFlag actor_hit_mode_active_flags[];
extern unsigned char actor_hit_anim_remap[];
extern float _builtin_fabsf(float);

void actor_hit_step_knockback_velocity(Fighter *p, short *step)
{
    float *speed;
    if ((p->info->flags18 & 1) == 1)
        return;
    speed = anim_step_distance_tables[p->anim];
    if (0.0f > speed[*step])
        return;
    p->velocity.x = math_sin_angle16(p->facing) * speed[*step];
    p->velocity.z = math_cos_angle16(p->facing) * speed[*step];
    ++*step;
    vector3_add_in_place(&p->position, &p->velocity);
}

void actor_hit_compute_launch_velocity(Fighter *p)
{
    Vec3 dir;
    Vec3 out;
    int angle;
    matrix_load_extension_identity();
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = actor_hit_launch_heights[p->anim];
    matrix_rotate_x_axis((unsigned short)(int)((-(float)p->tilt + 32.0f) * 737280.0f / 360.0f));
    matrix_transform_direction(&dir, &out);
    matrix_load_extension_identity();
    if (p->step == 2 || p->step == 3) {
        angle = ((int)((-(float)p->angle + 32.0f) * 737280.0f / 360.0f) + p->base_facing) & 0xffff;
        matrix_rotate_xz_by_angle(angle);
    } else {
        if (p->target)
            angle = ((int)((float)(32 - p->angle) * 737280.0f / 360.0f) + p->base_facing) & 0xffff;
        else
            angle = ((int)((float)(32 - p->angle) * 737280.0f / 360.0f) + p->heading) & 0xffff;
        matrix_rotate_xz_by_angle(angle);
    }
    matrix_transform_direction(&out, &dir);
    p->velocity.x = dir.x;
    p->velocity.y = dir.y;
    p->velocity.z = dir.z;
    p->acceleration.x = p->acceleration.z = 0.0f;
    p->acceleration.y = -1.0f;
}

int actor_hit_recovery_input_mask(Fighter *p)
{
    return p->control & 0x380;
}

int actor_hit_enter_tech_recovery(Fighter *p)
{
    actor_clear_valid_unless_subtype32((void *)p);
    if (p->position.y > p->floor + 100.0f || p->mode == 18) {
        player_audio_play_ko_and_voice(p->player, 0);
        if (p->mode != 18)
            actor_set_action(p, 16, 4);
        else
            actor_set_action(p, 16, 9);
    } else {
        p->position.y = p->floor + -1.0f;
        actor_set_action(p, 15, 2);
    }
    actor_add_score_meter(p->player, 1);
    return 0;
}

int actor_hit_try_tech_recovery(Fighter *p)
{
    if (actor_variant_hit_window_flags[p->mode].active && !(p->info->flags17 & 1) &&
        round_is_active_stage_three() && p->hp > 0.0f && p->stun && !p->guard_timer) {
        actor_hit_enter_tech_recovery(p);
        return 1;
    }
    return 0;
}

void actor_hit_reaction_dispatch(Fighter *p)
{
    switch (p->step) {
    case 0:
        actor_hit_reaction_enter(p);
        break;
    case 1:
        actor_hit_reaction_tick(p);
        break;
    }
}

void actor_hit_resolve_reaction_mode(Fighter *p)
{
    int mode;
    float distance;
    if (p->guard == 4) {
        p->prev_mode = p->mode;
        mode = p->mode;
        if (mode != 14 && mode != 15)
            p->mode = 15;
        return;
    }
    if (!(p->hp > 0.0f) && p->mode != 16) {
        p->prev_mode = p->mode;
        p->mode = 2;
        actor_clear_valid_unless_subtype32((void *)p);
        return;
    }
    if (p->info->flags18 & 32)
        return;
    if (p->info->kind == 46)
        return;
    if (p->hit_type == 160 && p->hold_timer)
        p->mode = 36;
    if (p->stance == 14) {
        p->mode = 8;
    } else if (p->stance == 14) {
        p->mode = 8;
    } else if (!collision_body_rising(p)) {
        switch (p->mode) {
        case 0:
        case 4:
        case 7:
        case 8:
        case 9:
        case 40:
        case 41:
        case 42:
        case 43:
        case 44:
        case 45:
            p->anim = actor_hit_anim_remap[p->anim];
            p->mode = 1;
            break;
        case 10:
            p->mode = 3;
            break;
        case 1:
        case 2:
        case 3:
        case 5:
        case 6:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 46:
            break;
        }
    }
    mode = p->mode;
    if (mode != 35 && mode != 36 && mode != 37 && mode != 38) {
        if (p->kind == 21) {
            p->prev_mode = p->mode;
            p->mode = 3;
            actor_clear_valid_unless_subtype32((void *)p);
        }
        if (p->kind == 35) {
            p->prev_mode = p->mode;
            p->mode = 29;
            actor_clear_valid_unless_subtype32((void *)p);
        }
        if (p->kind == 38) {
            p->prev_mode = p->mode;
            p->mode = 30;
            actor_clear_valid_unless_subtype32((void *)p);
        }
    }
    if (p->reaction == 5 && p->state != 6 && p->state != 7 && p->state != 10 && p->state != 14) {
        p->prev_mode = p->mode;
        p->mode = 13;
    }
    if (p->kind == 32) {
        if (p->prev_mode == 28) {
            p->prev_mode = p->mode;
            p->mode = 1;
            actor_clear_valid_unless_subtype32((void *)p);
        }
        if (p->kind == 32 && p->prev_mode == 38) {
            p->prev_mode = p->mode;
            if (10.0f > _builtin_fabsf(p->position.y - p->floor - p->size * 30.0f)) {
                p->position.y = p->floor + -1.0f;
                p->mode = 0;
            } else {
                p->mode = 1;
            }
            actor_clear_valid_unless_subtype32((void *)p);
        }
    }
    if (p->mode != 0 && p->mode != 1 && p->mode != 2 && p->mode != 3 && p->mode != 6 &&
        p->mode != 35 && p->mode != 36 && p->mode != 37 && p->mode != 26 && p->kind == 32) {
        if (p->prev_mode == p->mode) {
            p->prev_mode = p->mode;
            p->mode = 1;
            actor_clear_valid_unless_subtype32((void *)p);
        }
    }
    if (p->kind == 17 && p->mode == 13) {
        p->prev_mode = p->mode;
        p->mode = 1;
        actor_clear_valid_unless_subtype32((void *)p);
    }
    if (p->charge == 0.0f && (p->locked || !actor_hit_mode_active_flags[p->mode].active)) {
        p->tilt = 7;
        p->anim = 6;
        p->prev_mode = p->mode;
        p->mode = 2;
    }
}
#undef Fighter
#undef Info
#undef Node
#undef StateFlag
/* ==== section 3: actor_held_release_dispatch.c ==== */
#define Actor s3_Actor
#define Held s3_Held
#define Player s3_Player
typedef struct {
    char pad0[18];
    unsigned char flags;
} Held;
typedef struct {
    signed char active, id;
    char pad2[350];
    float speed;
    char pad356[1048 - 356];
    Held *held;
    char pad1052[14108 - 1052];
    signed char b14108;
    char pad14109[14157 - 14109];
    signed char holding;
} Actor;
typedef struct {
    char pad0[14112];
    signed char busy;
    char pad14113[14648 - 14113];
} Player;
#define player_table ((Player *)player_table)

void actor_held_release_by_flags(Actor *p)
{
    int mode;
    if (!p->holding)
        return;
    if (!(p->held->flags & 4) && !(p->held->flags & 8))
        return;
    mode = 0;
    if (p->held->flags & 8)
        mode = 2;
    if (p->held->flags & 4)
        mode++;
    actor_release_held_stones(p, mode, 0);
    if (!player_table[p->id].busy)
        audio_play_default_effect(p->id + 151);
}

void actor_held_release_tick(Actor *p)
{
    if (p->speed) {
        if ((p->held->flags & 12) == 12 || (p->held->flags & 32) || (!p->b14108 && p->holding))
            actor_held_release_by_flags(p);
    } else
        actor_release_held_stones(p, p->holding, 1);
}
#undef Actor
#undef Held
#undef Player
#undef player_table
/* ==== section 4: _sB.c ==== */
#define Fighter s4_Fighter
#define Info s4_Info
#define Node s4_Node
#define StateFlag s4_StateFlag
typedef ModelBlend Node;
typedef struct {
    unsigned char kind;
    char pad1[16];
    unsigned char flags17, flags18;
} Info;
typedef struct {
    signed char active;
    char pad[3];
} StateFlag;
typedef struct Fighter Fighter;
struct Fighter {
    signed char form, player, state;
    char pad03[0x15 - 0x03];
    signed char step, sub, b17, b18, b19;
    char pad1a[2];
    short timer, timer2, count, frame;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale, velocity, acceleration;
    char pad64[0xa8 - 0x64];
    signed char visible;
    char pada9[0x118 - 0xa9];
    Node *nodes[2];
    char pad120[0x130 - 0x120];
    signed char cooldown;
    signed char hit;
    char pad132[0x160 - 0x132];
    float hp;
    char pad164[4];
    float floor;
    char pad16c[0x418 - 0x16c];
    Info *info;
    char pad41c[0x430 - 0x41c];
    unsigned short control;
    char pad432[0x445 - 0x432];
    signed char show0, show1, show2;
    char pad448[0x3715 - 0x448];
    signed char stance, kind;
    char pad3717[0x371c - 0x3717];
    signed char holding, guard;
    char pad371e[3];
    signed char item;
    char pad3722[4];
    signed char b3726;
    char pad3727[0x3739 - 0x3727];
    signed char mode, prev_mode, row, tilt, angle, anim;
    signed char owner;
    char pad3740;
    signed char reaction, locked;
    unsigned char hit_type;
    char pad3744[0x3751 - 0x3744];
    signed char stun;
    char pad3752[0x3774 - 0x3752];
    Fighter *target;
    char pad3778[0x378c - 0x3778];
    float size;
    char pad3790[0x37bc - 0x3790];
    float charge;
    char pad37c0[0x3822 - 0x37c0];
    short guard_timer;
    char pad3824[6];
    short hold_timer;
    char pad382c[0x3850 - 0x382c];
    int facing;
    char pad3854[0x3864 - 0x3854];
    int base_facing;
    char pad3868[0x3938 - 0x3868];
};
extern ItemCategoryColumn item_definition_categories[];
extern void (*actor_hit_reaction_handlers[])(Fighter *);

void actor_hit_reaction_enter(Fighter *p)
{
    p->step++;
    p->sub = p->b17 = p->b18 = p->b19 = 0;
    p->velocity.x = p->velocity.z = p->velocity.y = p->acceleration.x = p->acceleration.z =
        p->acceleration.y = 0.0f;
    p->scale.x = p->scale.y = p->scale.z = p->size;
    p->visible = 1;
    p->b3726 = 0;
    p->stun = 0;
    p->guard_timer = 41;
    player_restore_display_state(p);
    p->show0 = 1;
    p->show1 = 1;
    p->show2 = 1;
    if (p->guard == 1)
        p->guard = 0;
    if (!p->holding || (p->info->flags18 & 32))
        actor_release_held_item_flagged(p);
    if (p->holding && p->item) {
        if (item_definition_categories[(unsigned char)p->item].flags & 2)
            actor_release_held_item_flagged(p);
    }
    player_owner_sector_update((void *)p);
    player_hit_feedback((void *)p);
    actor_hit_resolve_reaction_mode((void *)p);
    actor_held_release_tick((void *)p);
    actor_hit_start_vibration((void *)p);
    actor_hit_reaction_tick(p);
}

void actor_hit_reaction_tick(Fighter *p)
{
    if (p->cooldown && --p->cooldown > 0) {
    }
    if (actor_hit_recovery_input_mask((void *)p) && !p->stun)
        p->stun = 5;
    actor_hit_reaction_handlers[p->mode](p);
    if (p->guard_timer)
        p->guard_timer--;
}
#undef Fighter
#undef Info
#undef Node
#undef StateFlag
/* ==== section 5: actor_attack_combo_setup.c ==== */
#define Actor s5_Actor
#define ActorInfo s5_ActorInfo
#define Node s5_Node
typedef ModelBlend Node;
typedef struct {
    char pad0[5];
    unsigned char hits;
    char pad6[2];
    unsigned char level;
} ActorInfo;
typedef struct Actor Actor;
struct Actor {
    char pad_0[0x16];
    signed char phase; /* 0x16 */
    char pad_17[0x1c - 0x17];
    short timer; /* 0x1c */
    short timer2; /* 0x1e */
    short count; /* 0x20 */
    short field_22; /* 0x22 */
    char pad_24[0x28 - 0x24];
    Vec3 position; /* 0x28 */
    char pad_34[4];
    int heading; /* 0x38 */
    char pad_3c[0x4c - 0x3c];
    Vec3 velocity; /* 0x4c */
    Vec3 acceleration; /* 0x58 */
    char pad_64[0x118 - 0x64];
    Node *nodes[2]; /* 0x118 */
    char pad_120[0x418 - 0x120];
    ActorInfo *info; /* 0x418 */
    char pad_41c[0x3716 - 0x41c];
    signed char kind; /* 0x3716 */
    char pad_3717[0x373b - 0x3717];
    signed char row; /* 0x373b */
    char pad_373c;
    signed char angle; /* 0x373d */
    char pad_373e[0x3774 - 0x373e];
    Actor *target; /* 0x3774 */
    char pad_3778[0x3850 - 0x3778];
    int facing; /* 0x3850 */
    char pad_3854[0x3864 - 0x3854];
    int base_facing; /* 0x3864 */
};
extern signed char actor_combo_level_timers[][6];

void actor_attack_combo_start(Actor *a)
{
    int diff, duration;
    if ((a->kind == 32 || a->kind == 16) && a->target) {
        diff =
            (unsigned short)(a->heading - vec_heading_toward(&a->position, &a->target->position));
        if (diff & 0x8000) {
            diff |= 0xffff0000;
        }
        if (diff >= -16384 && diff <= 16384) {
            a->heading = actor_heading_to_target(a);
        } else if (diff > 0) {
            a->heading -= 0x4000;
        } else {
            a->heading += 0x4000;
        }
    }
    a->timer = actor_combo_level_timers[a->row][a->info->level - 1];
    actor_set_animation_pair(a, -1, 4, a->timer, -1, 4, a->timer);
    a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
        1.0f;
    a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
        1.0f;
    anim_channels_update_playback(a);
    duration = actor_anim_total_length(a);
    a->timer2 = -duration;
    if (a->timer2 <= 0) {
        a->timer2 = 1;
    }
    a->count = a->info->hits;
    if (--a->count <= 0) {
        a->count = 1;
    }
    if (a->target) {
        a->facing = a->base_facing - (int)((float)a->angle * 737280.0f / 360.0f);
    } else {
        a->facing = a->heading - (int)((float)a->angle * 737280.0f / 360.0f);
    }
    a->facing &= 0xffff;
    a->velocity.y = a->acceleration.y = 0.0f;
    a->field_22 = 0;
    a->phase++;
}
#undef Actor
#undef ActorInfo
#undef Node
/* ==== section 6: _sC.c ==== */
#define Fighter s6_Fighter
#define Info s6_Info
#define Node s6_Node
#define StateFlag s6_StateFlag
typedef ModelBlend Node;
typedef struct {
    unsigned char kind;
    char pad1[16];
    unsigned char flags17, flags18;
} Info;
typedef struct {
    signed char active;
    char pad[3];
} StateFlag;
typedef struct Fighter Fighter;
struct Fighter {
    signed char form, player, state;
    char pad03[0x15 - 0x03];
    signed char step, sub, b17, b18, b19;
    char pad1a[2];
    short timer, timer2, count, frame;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale, velocity, acceleration;
    char pad64[0xa8 - 0x64];
    signed char visible;
    char pada9[0x118 - 0xa9];
    Node *nodes[2];
    char pad120[0x130 - 0x120];
    signed char cooldown;
    signed char hit;
    char pad132[0x160 - 0x132];
    float hp;
    char pad164[4];
    float floor;
    char pad16c[0x418 - 0x16c];
    Info *info;
    char pad41c[0x430 - 0x41c];
    unsigned short control;
    char pad432[0x445 - 0x432];
    signed char show0, show1, show2;
    char pad448[0x3715 - 0x448];
    signed char stance, kind;
    char pad3717[0x371c - 0x3717];
    signed char holding, guard;
    char pad371e[3];
    signed char item;
    char pad3722[4];
    signed char b3726;
    char pad3727[0x3739 - 0x3727];
    signed char mode, prev_mode, row, tilt, angle, anim;
    signed char owner;
    char pad3740;
    signed char reaction, locked;
    unsigned char hit_type;
    char pad3744[0x3751 - 0x3744];
    signed char stun;
    char pad3752[0x3774 - 0x3752];
    Fighter *target;
    char pad3778[0x378c - 0x3778];
    float size;
    char pad3790[0x37bc - 0x3790];
    float charge;
    char pad37c0[0x3822 - 0x37c0];
    short guard_timer;
    char pad3824[6];
    short hold_timer;
    char pad382c[0x3850 - 0x382c];
    int facing;
    char pad3854[0x3864 - 0x3854];
    int base_facing;
    char pad3868[0x3938 - 0x3868];
};
#define anim_step_distance_tables ((float **)anim_step_distance_tables)
#define anim_command_bank_common (*(char **)&anim_command_bank_common)
#define player_table ((Fighter *)player_table)

void actor_attack_combo_start_anim(Fighter *p)
{
    actor_set_animation_pair(p, -1, 4, p->timer + 1, -1, 4, p->timer + 1);
    p->nodes[0]->blend94 = p->nodes[0]->blend98 = (float)(signed char)p->timer2;
    p->nodes[1]->blend94 = p->nodes[1]->blend98 = (float)(signed char)p->timer2;
    p->sub++;
    actor_attack_combo_advance_tick(p);
}

void actor_attack_combo_advance_tick(Fighter *p)
{
    if (--p->timer2 <= 0)
        anim_channels_update_playback(p);
    if (!(0.0f > anim_step_distance_tables[p->anim][p->frame])) {
        actor_hit_step_knockback_velocity((void *)p, &p->frame);
    } else {
        actor_set_animation_pair(p, -1, 4, p->timer + 2, -1, 4, p->timer + 2);
        if (p->count <= 1)
            p->count++;
        p->nodes[0]->blend94 = p->nodes[0]->blend98 = (float)(p->count - 1);
        p->nodes[1]->blend94 = p->nodes[1]->blend98 = (float)(p->count - 1);
        p->sub++;
    }
    if (--p->count <= 0) {
        if ((p->info->flags18 & 2) == 2) {
            p->count = 90;
            p->sub = 4;
            return;
        }
        if (p->charge == 0.0f)
            actor_set_action(p, 17, 0);
        else
            actor_set_action(p, 16, 0);
    }
}

void actor_attack_combo_recover_tick(Fighter *p)
{
    anim_channels_update_playback(p);
    if (--p->count <= 0) {
        if ((p->info->flags18 & 2) == 2) {
            p->count = 90;
            p->sub++;
            return;
        }
        if (p->charge == 0.0f)
            actor_set_action(p, 17, 0);
        else
            actor_set_action(p, 16, 0);
    }
}

void actor_attack_combo_hold_wait_tick(Fighter *p)
{
    Fighter *owner;
    anim_channels_update_playback(p);
    owner = &player_table[p->owner];
    if (owner->stance != 8 || owner->step != 8)
        p->count = 0;
    else if (owner->b17 >= 2)
        p->count = 0;
    if (--p->count <= 0)
        player_hit_apply_row_with_command((void *)owner, p->player,
                                          (unsigned char *)anim_command_bank_common + 2200);
}

void actor_attack_combo_dispatch(Fighter *p)
{
    if (p->sub > 0 && p->cooldown)
        return;
    switch (p->sub) {
    case 0:
        actor_attack_combo_start((void *)p);
        break;
    case 1:
        actor_attack_combo_start_anim(p);
        break;
    case 2:
        actor_attack_combo_advance_tick(p);
        break;
    case 3:
        actor_attack_combo_recover_tick(p);
        break;
    case 4:
        actor_attack_combo_hold_wait_tick(p);
        break;
    }
}
#undef Fighter
#undef Info
#undef Node
#undef StateFlag
#undef anim_command_bank_common
#undef anim_step_distance_tables
#undef player_table
/* ==== section 7: actor_landing_result.c ==== */
typedef struct {
    char pad00[40];
    float position[3];
    int pitch, heading;
    char pad3c[20];
    float velocity;
    char pad54[225];
    signed char mode;
} LandingActor;

int actor_launch_check_landing(int actor)
{
    LandingActor *p = (LandingActor *)actor;
    int result;
    if (p->velocity < 0.0f) {
        if ((result = actor_landing_check((int)p, 0, 0)) != 0) {
            actor_spawn_heavy_landing_effect((int)p);
            actor_clear_valid_unless_subtype32((void *)p);
            if (p->mode != 2)
                effect_spawn_pop_shrink((int)p->position, p->heading);
            if (result == 2)
                return 2;
            *(signed char *)((int)p + 0x371d) = 0;
            return 1;
        }
    }
    return 0;
}
/* ==== section 8: actor_launch_reaction_states.c ==== */
#define Actor s8_Actor
#define ActorInfo s8_ActorInfo
#define Node s8_Node
#define ScaleKey s8_ScaleKey
typedef struct {
    char pad[0x84];
    unsigned char state;
    char pad85[0x94 - 0x85];
    float s94, s98, s9c, sa0;
} Node;
typedef struct {
    unsigned char kind;
    char pad1[7];
    unsigned char subtype;
} ActorInfo;
typedef struct {
    short time;
    char pad2[2];
    float x, y, z;
} ScaleKey;
typedef struct Actor Actor;
struct Actor {
    signed char form, player;
    char pad02[0x16 - 0x02];
    signed char phase;
    char pad17[0x1c - 0x17];
    short timer, timer2, count, frame;
    char pad24[0x28 - 0x24];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale, velocity, acceleration;
    char pad64[0x118 - 0x64];
    Node *nodes[2];
    char pad120[0x12e - 0x120];
    short command;
    signed char cooldown;
    char pad131[0x135 - 0x131];
    signed char shadow;
    char pad136[0x160 - 0x136];
    float hp;
    char pad164[4];
    float floor;
    char pad16c[0x418 - 0x16c];
    ActorInfo *info;
    char pad41c[0x371c - 0x41c];
    signed char holding;
    char pad371d[0x3726 - 0x371d];
    signed char bounces;
    char pad3727[0x372c - 0x3727];
    signed char side;
    char pad372d[0x3739 - 0x372d];
    signed char mode;
    char pad373a;
    signed char row;
    char pad373c;
    signed char angle;
    char pad373e;
    signed char target_player;
    char pad3740[0x374a - 0x3740];
    signed char guard, button;
    char pad374c[0x378c - 0x374c];
    float size;
    char pad3790[0x37a0 - 0x3790];
    float gravity;
    char pad37a4[0x382e - 0x37a4];
    short guard_timer;
    unsigned short saved_command;
    char pad3832[0x3938 - 0x3832];
};
extern ScaleKey actor_launch_spiral_scale_keys[];

signed char actor_launch_check_wall_bounce(Actor *p)
{
    int angle, heading;
    Vec3 position;
    if (p->bounces >= 2)
        return 0;
    if (collision_regions_heading_wall_probe(p, 0.0f, actor_velocity_heading_angle16((void *)p),
                                             0x4000, &angle)) {
        p->bounces++;
        player_env_cue_play_fixed5(p->player);
        vib_actor_start_pattern(p, 11);
        position.x = p->position.x + p->velocity.x;
        position.z = p->position.z + p->velocity.z;
        heading = vec_heading_toward(&position, &p->position);
        if ((unsigned short)(heading - angle + 0x2000) < 0x4000) {
            p->mode = 18;
            p->phase = 0;
            p->heading = angle;
            actor_set_animation_pair(p, -1, 4, 58, -1, 4, 58);
            p->nodes[0]->s9c = p->nodes[0]->sa0 = p->nodes[1]->s9c = p->nodes[1]->sa0 = 1.0f;
            p->nodes[0]->s94 = p->nodes[1]->s94 = p->nodes[0]->s98 = p->nodes[1]->s98 = 1.0f;
            effect_spawn_growing_burst(&p->position, p->heading);
            if (p->position.y < p->floor)
                p->position.y = p->floor;
            p->timer = 20;
            p->timer2 = 13;
            p->count = 35;
            p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
            p->velocity.y = -0.0f;
            p->acceleration.y = -1.0f;
            camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        } else {
            switch ((angle + 0x2000) & 0xc000) {
            case 0:
            case 0x8000:
                p->velocity.x /= -2.0f;
                p->velocity.z /= 2.0f;
                break;
            case 0x4000:
            case 0xc000:
                p->velocity.x /= 2.0f;
                p->velocity.z /= -2.0f;
                break;
            }
            return 0;
        }
        return 1;
    }
    return 0;
}

void actor_launch_knockback_init(Actor *p)
{
    float d;
    matrix_extract_origin_thunk(
        (*((char **)(player_table_node2 + (((short)p->player) * ((short)0x3938))))) + 40,
        &p->position);
    actor_hit_compute_launch_velocity((void *)p);
    p->timer = 0;
    p->count = 3;
    p->side = 0;
    p->timer2 = (int)((d = p->velocity.y / p->acceleration.y) < 0.0f ? -d : d);
    if (p->info->kind != 1 && p->info->kind != 2) {
        switch (p->row) {
        case 0:
        case 2:
        case 3:
        default:
            p->frame = 39;
            break;
        case 1:
            p->frame = 49;
            p->side = 1;
            break;
        }
    } else {
        switch (p->info->subtype) {
        case 1:
        default:
            switch (p->row) {
            case 0:
            case 2:
            case 3:
                p->frame = 39;
                break;
            case 1:
                p->frame = 49;
                p->side = 1;
                break;
            }
            break;
        case 2:
            switch (p->row) {
            case 0:
            case 2:
            case 3:
                p->frame = 49;
                p->row = 1;
                p->side = 1;
                break;
            case 1:
                p->frame = 39;
                p->row = 0;
                break;
            }
            break;
        case 3:
            p->frame = 45;
            effect_marker_spawn(p->player);
            break;
        case 4:
            p->frame = 45;
            break;
        case 5:
            p->frame = 91;
            p->heading = (int)((-(float)p->angle + 32.0f) * 737280.0f / 360.0f) & 0xffff;
            p->side = 1;
            break;
        }
    }
    actor_set_animation_pair(p, -1, 4, p->frame, -1, 4, p->frame);
    anim_channels_update_playback(p);
    if (!(p->hp > 0.0f) && p->holding)
        actor_end_launch_form(p);
    p->phase++;
}

void actor_launch_knockback_tick(Actor *p)
{
    if (p->count == 0) {
        if (actor_launch_check_wall_bounce(p))
            return;
    } else
        p->count--;
    if (p->timer2)
        p->timer2--;
    anim_channels_update_playback(p);
    switch (p->frame) {
    case 39:
    case 49:
        switch (p->timer) {
        case 0:
            if (p->nodes[0]->state == 64) {
                actor_set_animation_pair(p, -1, 4, p->frame + 1, -1, 4, p->frame + 1);
                p->nodes[0]->s94 = p->nodes[0]->s98 = (float)(signed char)p->timer2;
                p->nodes[1]->s94 = p->nodes[1]->s98 = (float)(signed char)p->timer2;
                p->timer++;
            }
            break;
        case 1:
            if (p->velocity.y < 0.0f) {
                actor_set_animation_pair(p, -1, 4, p->frame + 2, -1, 4, p->frame + 2);
                p->timer2 = (int)(p->position.y * 2.0f / p->acceleration.y);
                if (p->timer2 < 0)
                    p->timer2 = -p->timer2;
                p->timer2 = (int)math_signed_sqrt((float)p->timer2);
                p->nodes[0]->s94 = p->nodes[0]->s98 = (float)(signed char)p->timer2;
                p->nodes[1]->s94 = p->nodes[1]->s98 = (float)(signed char)p->timer2;
                p->timer++;
            }
            break;
        }
        break;
    case 45:
        break;
    default:
        break;
    }
    switch (actor_launch_check_landing((int)p)) {
    case 1:
        actor_bounce_land_impact(p);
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

void actor_launch_knockback_dispatch(Actor *p)
{
    if (p->phase > 0 && p->cooldown)
        return;
    switch (p->phase) {
    case 0:
        actor_launch_knockback_init(p);
        break;
    case 1:
        actor_launch_knockback_tick(p);
        break;
    }
    if (p->phase && actor_hit_try_tech_recovery((void *)p))
        return;
}

void actor_launch_tumble_init(Actor *p)
{
    actor_hit_compute_launch_velocity((void *)p);
    matrix_extract_origin_thunk(
        (*((char **)(player_table_node2 + (((short)p->player) * ((short)0x3938))))) + 40,
        &p->position);
    actor_set_animation_pair(p, -1, 4, 45, -1, 4, 45);
    p->nodes[0]->s9c = p->nodes[0]->sa0 = p->nodes[1]->s9c = p->nodes[1]->sa0 = 1.0f;
    p->nodes[0]->s94 = p->nodes[1]->s94 = p->nodes[0]->s98 = p->nodes[1]->s98 = 1.0f;
    anim_channels_update_playback(p);
    p->side = 0;
    effect_marker_spawn(p->player);
    p->phase++;
}

void actor_launch_tumble_air_tick(Actor *p)
{
    if (actor_launch_check_wall_bounce(p))
        return;
    switch (actor_launch_check_landing((int)p)) {
    case 1:
        p->velocity.x *= 0.5f;
        p->velocity.z *= 0.5f;
        p->velocity.y = 11.6f;
        p->acceleration.y = -0.97f;
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        actor_set_animation_pair(p, -1, 4, 46, -1, 4, 46);
        actor_spawn_heavy_landing_effect(p);
        actor_clear_valid_unless_subtype32((void *)p);
        if (p->shadow != 2)
            effect_spawn_pop_shrink(&p->position, p->heading);
        p->phase++;
        return;
    case 2:
        actor_landing_enter_snap(p);
        return;
    default:
        anim_channels_update_playback(p);
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        break;
    }
}

void actor_launch_tumble_bounce_tick(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        actor_set_action(p, 14, p->side);
        actor_spawn_heavy_landing_effect(p);
        actor_clear_valid_unless_subtype32((void *)p);
        if (p->shadow != 2)
            effect_spawn_pop_shrink(&p->position, p->heading);
        return;
    }
    anim_channels_update_playback(p);
}

void actor_launch_tumble_dispatch(Actor *p)
{
    if (p->phase > 0 && p->cooldown)
        return;
    switch (p->phase) {
    case 0:
        actor_launch_tumble_init(p);
        break;
    case 1:
        actor_launch_tumble_air_tick(p);
        break;
    case 2:
        actor_launch_tumble_bounce_tick(p);
        break;
    }
    if (p->phase && actor_hit_try_tech_recovery((void *)p))
        return;
}

void actor_launch_popup_init(Actor *p)
{
    matrix_extract_origin_thunk(
        (*((char **)(player_table_node2 + (((short)p->player) * ((short)0x3938))))) + 40,
        &p->position);
    actor_hit_compute_launch_velocity((void *)p);
    switch (p->info->subtype) {
    case 0:
    default:
        switch (p->row) {
        case 0:
        case 2:
        case 3:
            actor_set_animation_pair(p, -1, 4, 70, -1, 4, 70);
            p->side = 0;
            p->velocity.y = 15.0f;
            break;
        case 1:
            actor_set_animation_pair(p, -1, 4, 68, -1, 4, 68);
            p->side = 1;
            p->velocity.y = 15.0f;
            break;
        }
        break;
    case 1:
        actor_set_animation_pair(p, -1, 4, 70, -1, 4, 70);
        p->side = 0;
        p->velocity.y = 15.0f;
        break;
    case 2:
        actor_set_animation_pair(p, -1, 4, 68, -1, 4, 68);
        p->side = 1;
        p->velocity.y = 15.0f;
        break;
    }
    p->nodes[0]->s9c = p->nodes[0]->sa0 = p->nodes[1]->s9c = p->nodes[1]->sa0 = 1.0f;
    p->nodes[0]->s94 = p->nodes[1]->s94 = p->nodes[0]->s98 = p->nodes[1]->s98 = 1.0f;
    anim_channels_update_playback(p);
    p->phase++;
}

void actor_launch_popup_air_tick(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    switch (actor_launch_check_landing((int)p)) {
    case 1:
        p->velocity.x *= 0.5f;
        p->velocity.z *= 0.5f;
        p->velocity.y = 11.6f;
        p->acceleration.y = -0.97f;
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        if (p->side == 0)
            actor_set_animation_pair(p, -1, 4, 42, -1, 4, 42);
        else
            actor_set_animation_pair(p, -1, 4, 52, -1, 4, 52);
        actor_spawn_heavy_landing_effect(p);
        actor_clear_valid_unless_subtype32((void *)p);
        if (p->shadow != 2)
            effect_spawn_pop_shrink(&p->position, p->heading);
        p->phase++;
        return;
    case 2:
        actor_landing_enter_snap(p);
        return;
    default:
        anim_channels_update_playback(p);
    }
}

void actor_launch_popup_bounce_tick(Actor *p)
{
    if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        actor_set_action(p, 14, p->side);
        actor_spawn_heavy_landing_effect(p);
        actor_clear_valid_unless_subtype32((void *)p);
        if (p->shadow != 2)
            effect_spawn_pop_shrink(&p->position, p->heading);
        return;
    }
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_launch_popup_dispatch(Actor *p)
{
    if (p->phase > 0 && p->cooldown)
        return;
    switch (p->phase) {
    case 0:
        actor_launch_popup_init(p);
        break;
    case 1:
        actor_launch_popup_air_tick(p);
        break;
    case 2:
        actor_launch_popup_bounce_tick(p);
        break;
    }
}

void actor_launch_slam_init(Actor *p)
{
    p->heading = actor_heading_to_target(p);
    actor_set_animation_pair(p, -1, 4, 43, -1, 4, 43);
    p->nodes[0]->s9c = p->nodes[0]->sa0 = p->nodes[1]->s9c = p->nodes[1]->sa0 = 1.0f;
    p->nodes[0]->s94 = p->nodes[1]->s94 = p->nodes[0]->s98 = p->nodes[1]->s98 = 1.0f;
    actor_hit_compute_launch_velocity((void *)p);
    p->velocity.y = 16.666666f;
    p->acceleration.y = -1.3888888f;
    p->side = 1;
    p->phase++;
}

void actor_launch_slam_impact_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        actor_set_animation_pair(p, -1, 4, 44, -1, 4, 44);
        actor_spawn_heavy_landing_effect(p);
        actor_clear_valid_unless_subtype32((void *)p);
        if (p->shadow != 2)
            effect_spawn_pop_shrink(&p->position, p->heading);
        p->phase++;
    }
}

void actor_launch_slam_air_tick(Actor *p)
{
    anim_channels_update_playback(p);
    switch (actor_launch_check_landing((int)p)) {
    case 1:
        p->velocity.x *= 0.5f;
        p->velocity.z *= 0.5f;
        p->velocity.y = 11.6f;
        p->acceleration.y = -0.97f;
        actor_set_animation_pair(p, -1, 4, 52, -1, 4, 52);
        p->phase++;
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        actor_spawn_heavy_landing_effect(p);
        actor_clear_valid_unless_subtype32((void *)p);
        if (p->shadow != 2)
            effect_spawn_pop_shrink(&p->position, p->heading);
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

void actor_launch_slam_bounce_tick(Actor *p)
{
    anim_channels_update_playback(p);
    switch (actor_launch_check_landing((int)p)) {
    case 1:
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        actor_set_action(p, 14, p->side);
        actor_spawn_heavy_landing_effect(p);
        actor_clear_valid_unless_subtype32((void *)p);
        if (p->shadow != 2)
            effect_spawn_pop_shrink(&p->position, p->heading);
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

void actor_launch_slam_dispatch(Actor *p)
{
    if (p->phase > 0 && p->cooldown)
        return;
    switch (p->phase) {
    case 0:
        actor_launch_slam_init(p);
        break;
    case 1:
        actor_launch_slam_impact_tick(p);
        break;
    case 2:
        actor_launch_slam_air_tick(p);
        break;
    case 3:
        actor_launch_slam_bounce_tick(p);
        break;
    }
}

void actor_launch_blowback_init(Actor *p)
{
    p->heading = actor_heading_to_target(p);
    actor_hit_compute_launch_velocity((void *)p);
    actor_set_animation_pair(p, -1, 4, 47, -1, 4, 47);
    p->nodes[0]->s9c = p->nodes[0]->sa0 = p->nodes[1]->s9c = p->nodes[1]->sa0 = 1.0f;
    p->nodes[0]->s94 = p->nodes[1]->s94 = p->nodes[0]->s98 = p->nodes[1]->s98 = 1.0f;
    p->phase++;
}

void actor_launch_blowback_rise_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        matrix_extract_origin_thunk(
            (*((char **)(player_table_node2 + (((short)p->player) * ((short)0x3938))))) + 40,
            &p->position);
        actor_set_animation_pair(p, -1, 4, 48, -1, 4, 48);
        p->nodes[0]->s9c = p->nodes[0]->sa0 = p->nodes[1]->s9c = p->nodes[1]->sa0 = 1.0f;
        p->nodes[0]->s94 = p->nodes[1]->s94 = p->nodes[0]->s98 = p->nodes[1]->s98 = 1.0f;
        p->side = 1;
        p->phase++;
    }
}

void actor_launch_blowback_air_tick(Actor *p)
{
    if (actor_launch_check_wall_bounce(p))
        return;
    switch (actor_launch_check_landing((int)p)) {
    case 1:
        p->velocity.x *= 0.5f;
        p->velocity.z *= 0.5f;
        p->velocity.y = 11.6f;
        p->acceleration.y = -0.97f;
        actor_set_animation_pair(p, -1, 4, 52, -1, 4, 52);
        p->phase++;
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        actor_spawn_heavy_landing_effect(p);
        actor_clear_valid_unless_subtype32((void *)p);
        if (p->shadow != 2)
            effect_spawn_pop_shrink(&p->position, p->heading);
        return;
    case 2:
        actor_landing_enter_snap(p);
        return;
    default:
        anim_channels_update_playback(p);
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        break;
    }
}

void actor_launch_blowback_bounce_tick(Actor *p)
{
    anim_channels_update_playback(p);
    switch (actor_launch_check_landing((int)p)) {
    case 1:
        actor_set_action(p, 14, p->side);
        actor_spawn_heavy_landing_effect(p);
        actor_clear_valid_unless_subtype32((void *)p);
        if (p->shadow != 2)
            effect_spawn_pop_shrink(&p->position, p->heading);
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

void actor_launch_blowback_dispatch(Actor *p)
{
    if (p->phase > 0 && p->cooldown)
        return;
    switch (p->phase) {
    case 0:
        actor_launch_blowback_init(p);
        break;
    case 1:
        actor_launch_blowback_rise_tick(p);
        break;
    case 2:
        actor_launch_blowback_air_tick(p);
        break;
    case 3:
        actor_launch_blowback_bounce_tick(p);
        break;
    }
    if (p->phase && actor_hit_try_tech_recovery((void *)p))
        return;
}

void actor_launch_spiral_scale_step(Actor *p)
{
    signed char i;
    float span;
    for (i = 0; actor_launch_spiral_scale_keys[i].time <= p->timer; i++)
        ;
    span = (float)(actor_launch_spiral_scale_keys[i].time - p->timer);
    p->scale.x += (actor_launch_spiral_scale_keys[i].x * p->size - p->scale.x) / span;
    p->scale.y += (actor_launch_spiral_scale_keys[i].y * p->size - p->scale.y) / span;
    p->scale.z += (actor_launch_spiral_scale_keys[i].z * p->size - p->scale.z) / span;
}

void actor_launch_spiral_init(Actor *p)
{
    actor_set_animation_pair(p, -1, 4, 63, -1, 4, 63);
    p->nodes[0]->s9c = p->nodes[0]->sa0 = p->nodes[1]->s9c = p->nodes[1]->sa0 = 1.0f;
    p->nodes[0]->s94 = p->nodes[1]->s94 = p->nodes[0]->s98 = p->nodes[1]->s98 = 1.0f;
    p->timer = 0;
    p->scale.x = actor_launch_spiral_scale_keys[0].x * p->size;
    p->scale.y = actor_launch_spiral_scale_keys[0].y * p->size;
    p->scale.z = actor_launch_spiral_scale_keys[0].z * p->size;
    if (p->target_player != -1) {
        p->saved_command = (1 << p->target_player) ^ p->command;
        p->button = 2;
    } else
        p->saved_command = p->command;
    p->phase++;
}

void actor_launch_spiral_tick(Actor *p)
{
    float speed;
    p->button = 2;
    p->timer++;
    if (p->timer >= 17 && p->timer <= 60) {
        p->heading = (unsigned short)(p->heading + 0x5d1);
        speed = 3.57f;
        p->position.x += speed * math_sin_angle16(p->heading);
        p->position.z += speed * math_cos_angle16(p->heading);
    }
    actor_launch_spiral_scale_step(p);
    if (anim_channels_update_playback(p))
        actor_set_action(p, 16, 0);
}

void actor_launch_spiral_dispatch(Actor *p)
{
    if (p->phase > 0 && p->cooldown)
        return;
    switch (p->phase) {
    case 0:
        actor_launch_spiral_init(p);
        break;
    case 1:
        actor_launch_spiral_tick(p);
        break;
    }
}

void actor_launch_guardbreak_init(Actor *p)
{
    actor_hit_compute_launch_velocity((void *)p);
    p->velocity.y = 16.0f;
    p->acceleration.y = -1.0f;
    if (p->side == 0)
        actor_set_animation_pair(p, -1, 4, 66, -1, 4, 66);
    else
        actor_set_animation_pair(p, -1, 4, 79, -1, 4, 79);
    p->nodes[0]->s9c = p->nodes[0]->sa0 = p->nodes[1]->s9c = p->nodes[1]->sa0 = 1.0f;
    p->nodes[0]->s94 = p->nodes[1]->s94 = p->nodes[0]->s98 = p->nodes[1]->s98 = 1.0f;
    p->phase++;
}

void actor_launch_guardbreak_air_tick(Actor *p)
{
    anim_channels_update_playback(p);
    switch (actor_landing_check(p, 0, 0)) {
    case 2:
        actor_landing_enter_snap(p);
        return;
    }
    if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        p->phase++;
        actor_spawn_heavy_landing_effect(p);
        actor_clear_valid_unless_subtype32((void *)p);
        if (p->shadow != 2)
            effect_spawn_pop_shrink(&p->position, p->heading);
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_launch_guardbreak_recover_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        if (p->hp > 0.0f)
            actor_set_action(p, 15, 0);
        else
            actor_set_action(p, 14, p->side);
    }
}

void actor_launch_guardbreak_dispatch(Actor *p)
{
    p->guard_timer = 0;
    p->guard = 2;
    switch (p->phase) {
    case 0:
        actor_launch_guardbreak_init(p);
        break;
    case 1:
        actor_launch_guardbreak_air_tick(p);
        break;
    case 2:
        actor_launch_guardbreak_recover_tick(p);
        break;
    }
}

void actor_launch_stagger_init(Actor *p)
{
    if (p->info->subtype)
        actor_set_animation_pair(p, -1, 4, 82, -1, 4, 82);
    else
        actor_set_animation_pair(p, -1, 4, 65, -1, 4, 65);
    p->nodes[0]->s9c = p->nodes[0]->sa0 = p->nodes[1]->s9c = p->nodes[1]->sa0 = 1.0f;
    p->nodes[0]->s94 = p->nodes[1]->s94 = p->nodes[0]->s98 = p->nodes[1]->s98 = 1.0f;
    effect_marker_spawn(p->player);
    if (p->target_player == -1)
        p->heading = actor_heading_to_target(p);
    else
        p->heading = vec_heading_toward(&p->position, player_table_positions +
                                                          (short)p->target_player * (short)0x3938);
    p->velocity.y = 0.0f;
    p->acceleration.y = p->gravity;
    p->phase++;
}

void actor_launch_stagger_tick(Actor *p)
{
    switch (actor_landing_check(p, 0, 0)) {
    case 1:
        p->velocity.y = 0.0f;
        break;
    case 2:
        actor_landing_enter_snap(p);
        return;
    }
    p->velocity.y += p->gravity;
    p->position.y += p->velocity.y;
    if (anim_channels_update_playback(p)) {
        actor_set_action(p, 16, 7);
        p->nodes[0]->s9c = p->nodes[0]->sa0 = p->nodes[1]->s9c = p->nodes[1]->sa0 = 1.0f;
        p->nodes[0]->s94 = p->nodes[1]->s94 = p->nodes[0]->s98 = p->nodes[1]->s98 = 1.0f;
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_launch_stagger_dispatch(Actor *p)
{
    if (p->phase > 0 && p->cooldown)
        return;
    switch (p->phase) {
    case 0:
        actor_launch_stagger_init(p);
        break;
    case 1:
        actor_launch_stagger_tick(p);
        break;
    }
}

void actor_launch_flatten_init(Actor *p)
{
    camera_slot_start_shake(3, 1, 20, 10, 20, 0);
    actor_set_animation_pair(p, -1, 4, 53, -1, 4, 53);
    p->nodes[0]->s9c = p->nodes[0]->sa0 = p->nodes[1]->s9c = p->nodes[1]->sa0 = 1.0f;
    p->nodes[0]->s94 = p->nodes[1]->s94 = p->nodes[0]->s98 = p->nodes[1]->s98 = 1.0f;
    anim_channels_update_playback(p);
    player_voice_play(p, 63);
    p->side = 0;
    p->frame = 60;
    p->scale.x = p->size * 1.3f;
    p->scale.y = p->size * 0.2f;
    p->scale.z = p->size * 1.3f;
    p->phase++;
}

void actor_launch_flatten_hold_tick(Actor *p)
{
    if (--p->frame == 0) {
        p->frame = 3;
        p->phase++;
    }
}

void actor_launch_flatten_squeeze_tick(Actor *p)
{
    p->scale.x -= p->size * 0.1f;
    p->scale.y = p->size * 0.1f;
    p->scale.z -= p->size * 0.1f;
    if (--p->frame == 0) {
        p->frame = 5;
        player_sfx_play(p->player, 30);
        p->phase++;
    }
}

void actor_launch_flatten_pop_tick(Actor *p)
{
    p->scale.x = p->size * 1.0f;
    p->scale.y += p->size * 0.3f;
    p->scale.z = p->size * 1.0f;
    if (--p->frame == 0) {
        p->frame = 3;
        p->phase++;
    }
}

void actor_launch_flatten_settle_tick(Actor *p)
{
    p->scale.x = p->size * 1.0f;
    p->scale.y -= p->size * 0.2f;
    p->scale.z = p->size * 1.0f;
    if (--p->frame == 0)
        actor_set_action(p, 14, p->side);
}

void actor_launch_flatten_dispatch(Actor *p)
{
    p->guard_timer = 0;
    p->guard = 2;
    switch (p->phase) {
    case 0:
        actor_launch_flatten_init(p);
        break;
    case 1:
        actor_launch_flatten_hold_tick(p);
        break;
    case 2:
        actor_launch_flatten_squeeze_tick(p);
        break;
    case 3:
        actor_launch_flatten_pop_tick(p);
        break;
    case 4:
        actor_launch_flatten_settle_tick(p);
        break;
    }
}
#undef Actor
#undef ActorInfo
#undef Node
#undef ScaleKey
