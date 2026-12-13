/* @unit 0c149560-0c149d6e @fill 00 -extra=a=400 */
#include "ps2_effect_player.h"
#include "ps2_math.h"
#include "ps2_actor.h"
extern char effect_mode_object_origins[];
typedef struct {
    char pad[120];
    int a120;
    int a124;
} EffectLink;
typedef struct {
    char pad[0x41d];
    signed char mode;
} EffectOwner;
typedef struct {
    int model;
    int pad;
} PlayerModel;
typedef struct {
    signed char tag, player;
    char pad[0x9a0 - 2];
    int anchor;
} OwnerActor;
extern char effect_beam_mode_collision_configs[];
extern PlayerAttachColumn player_table_parts[];
extern signed char boss_player_index;
extern PlayerModel player_model_banks_b[];
typedef struct EffectState {
    signed char tag;
    signed char player;
    signed char slot;
    char pad_03;
    void (*step)(struct EffectState *);
    char pad_08[8];
    void *owner;
    signed char phase;
    signed char state;
    signed char substate;
    signed char tick;
    char pad_18[0x1c - 0x18];
    short duration;
    char pad_1e[0x26 - 0x1e];
    signed char flag_26;
    char pad_27;
    Vec3 origin;
    int pitch, heading, spin;
    float scale_x, scale_y, scale_z;
    char pad_4c[0x64 - 0x4c];
    float position[3];
    char pad_70[0xa4 - 0x70];
    void *anchor;
    signed char visible;
    signed char kind;
    char pad_aa[2];
    unsigned short flags;
    char pad_ae[0xb4 - 0xae];
    float red, green, blue;
    char pad_c0[0xc8 - 0xc0];
    EffectLink *link;
    char pad_cc[0x128 - 0xcc];
    short include;
    short exclude[2];
    short complement;
    signed char flash_timer;
    char pad_131;
    signed char hit;
    char pad_133[0x160 - 0x133];
    float health;
} EffectState;
void collision_body_config_copy(EffectState *, void *);
void matrix_extract_translation_vec3(float *, float *);
void player_voice_play_at(int, int, float *);
extern int model_bank_get_part_count(int, int);
extern EffectState *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(EffectState *, int, int);
extern void player_init_health_for_stage_tier(EffectState *, int);
void effect_beam_transition_tick(EffectState *);

typedef struct {
    char head[40];
    float matrix[16];
    char pad[16];
    int pitch, yaw;
    char tail[16];
} Bone;
typedef struct {
    char pad0[53];
    signed char dir;
    short dist;
} ModeLogic;
typedef struct ModePlayer {
    char pad0[0x468];
    Bone bones[9];
    char pad[0x3715 - 0x468 - 9 * 0x90];
    signed char mode;
    char pad3716[0x3732 - 0x3716];
    signed char sub;
    char pad3733[0x38f8 - 0x3733];
    ModeLogic logic;
    char pad3930[14648 - 0x38f8 - sizeof(ModeLogic)];
} ModePlayer;
extern GamePlayer player_table[];
#define player_table ((ModePlayer *)player_table) /* this unit's view */
extern char player_table_present[];
extern void vec3_transform_point_with_matrix(Vec3 *, float *);
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void effect_delayed_beam_spawn_attack4(signed char, signed char, Vec3 *, Vec3 *, float);
void effect_set_mode_timer(EffectState *obj, int mode, int duration);
void effect_init_variant_masks(EffectState *obj, int index);

void effect_init_variant_masks(EffectState *obj, int index)
{
    collision_body_config_copy(
        obj, (void *)(((unsigned int)effect_beam_mode_collision_configs) + index * 12));
    obj->include = 1 << obj->player;
    obj->exclude[0] = ~(1 << obj->player) & obj->exclude[0];
    obj->exclude[1] = ~(1 << obj->player) & obj->exclude[1];
    obj->complement = ~(1 << obj->player);
}

void effect_set_mode_timer(EffectState *obj, int mode, int duration)
{
    obj->state = mode;
    obj->substate = 0;
    if (mode == 1) {
        obj->duration = duration;
    }
}

void effect_hit_flash_tick(EffectState *obj)
{
    float position[3];
    if (obj->hit) {
        obj->hit = 0;
        obj->flash_timer = 10;
        matrix_extract_translation_vec3(obj->position, position);
        player_voice_play_at((int)((char *)player_table + obj->player * 0x3938), 11, position);
        if (!(obj->health > 0.0f)) {
            effect_set_mode_timer(obj, 5, 0);
            obj->flash_timer = 0;
            return;
        }
    }
    if (obj->flash_timer > 0) {
        obj->flags |= 0x200;
        obj->red = 1.0f;
        obj->green = obj->blue = 0.3f;
        --obj->flash_timer;
    } else {
        obj->flags &= 0xfdff;
    }
}

void *effect_mode_object_spawn(OwnerActor *owner, int slot)
{
    EffectState *o;

    if ((o = object_create_with_initializer(
             2, 0, model_bank_get_part_count(1, player_model_banks_b[owner->player].model))) != 0) {
        model_bank_bind_object_parts(o, 1, player_model_banks_b[owner->player].model);
        o->flags = 31;
        o->kind = 33;
        o->red = o->green = o->blue = 1.0f;
        o->step = effect_beam_transition_tick;
        o->player = owner->player;
        o->owner = owner;
        o->slot = slot;
        o->scale_x = o->scale_y = o->scale_z = 0.0f;
        o->anchor = &owner->anchor;
        o->origin = ((Vec3 *)effect_mode_object_origins)[o->slot];
        o->pitch = o->heading = o->spin = 0;
        effect_init_variant_masks(o, 1);
        player_init_health_for_stage_tier(o, 7);
        return o;
    }
    return 0;
}

void effect_mode_wait_hidden(EffectState *obj)
{
    char *owner = player_table_parts[boss_player_index].data;
    int mode;

    switch (obj->substate) {
    case 0:
        obj->visible = 0;
        obj->origin = ((Vec3 *)effect_mode_object_origins)[obj->slot];
        obj->scale_x = obj->scale_y = obj->scale_z = 0.0f;
        obj->link->a124 = 0;
        obj->link->a120 = 0;
        effect_init_variant_masks(obj, 1);
        obj->substate++;
    case 1:
        mode = (*(EffectOwner **)(owner + 16))->mode;
        if (mode == 5 || mode == 4 || mode == 7)
            break;
        if (obj->duration > 0)
            obj->duration--;
        if (obj->duration == 0)
            effect_set_mode_timer(obj, 2, 0);
    }
}

void effect_mode_blink_in(EffectState *obj)
{
    switch (obj->substate) {
    case 0:
        obj->visible = 1;
        obj->origin = ((Vec3 *)effect_mode_object_origins)[obj->slot];
        obj->scale_x = obj->scale_y = obj->scale_z = 1.0f;
        obj->link->a124 = 0;
        obj->link->a120 = 0;
        obj->duration = 30;
        obj->substate++;
    case 1:
        if (obj->duration & 4)
            obj->visible = 0;
        else
            obj->visible = 1;
        if (--obj->duration <= 0) {
            obj->visible = 1;
            effect_set_mode_timer(obj, 3, 0);
        }
    }
}

void effect_beam_wait_for_charge(EffectState *obj)
{
    ModePlayer *player = &player_table[boss_player_index];
    switch (obj->substate) {
    case 0:
        obj->duration = 120;
        obj->visible = 1;
        obj->origin = ((Vec3 *)effect_mode_object_origins)[obj->slot];
        obj->scale_x = obj->scale_y = obj->scale_z = 1.0f;
        effect_init_variant_masks(obj, 0);
        obj->substate++;
    case 1:
        if (player->mode == 7 && player->sub == 3)
            effect_set_mode_timer(obj, 4, 0);
    }
}

void effect_beam_aim_and_fire(EffectState *obj)
{
    ModePlayer *player = &player_table[boss_player_index];
    ModeLogic *logic = &player->logic;
    Vec3 origin, offset, delta;
    float sine, x, cosine, z, a;
    int diff, angle;
    struct {
        Bone *bone;
        signed char who;
    } args;
    signed char attacker;
    (void)&args;
    switch (obj->substate) {
    case 0:
        obj->duration = 20;
        obj->substate++;
        matrix_extract_translation_vec3(obj->position, &origin.x);
        player_voice_play_at((int)player, 6, &origin.x);
        {
            int yaw = (args.bone = player->bones + 8)->yaw;
            if (yaw & 0x8000)
                (player->bones + 8)->yaw |= 0xffff0000;
        }
    case 1:
        diff = (logic->dir << 8) - (player->bones + 8)->yaw;
        if (diff > 32768)
            diff -= 65536;
        if (diff < -32768)
            diff += 65536;
        if (diff >= 0) {
            if (diff >= 910) {
                (player->bones + 8)->yaw += 910;
                return;
            }
        } else if (diff <= -910) {
            (player->bones + 8)->yaw -= 910;
            goto done;
        }
        (player->bones + 8)->yaw += diff;
        obj->substate++;
        obj->tick = 0;
        break;
    case 2:
        switch (obj->tick) {
        case 0:
            obj->tick++;
            break;
        default:
            offset.x = 0;
            offset.y = 0;
            offset.z = -((float)logic->dist * 1.0f);
            matrix_extract_translation_vec3(obj->position, &delta.x);
            vec3_transform_point_with_matrix(&offset, obj->position);
            offset.y = 0;
            vector3_subtract(&origin, &offset, &delta);
            a = logic->dir >= 0 ? 60.0f : -60.0f;
            angle = (int)(a * 182.0f);
            sine = math_sin_angle16(angle);
            x = (cosine = math_cos_angle16(angle), origin.x);
            origin.x = x * cosine - (z = origin.z) * sine;
            if (0U)
                obj->origin.x = x;
            z *= cosine;
        rotate_z : {
            float sin_term = sine;
            origin.z = z + sin_term * x;
        }
            vector3_add(&origin, &origin, &delta);
            {
                Vec3 *from, *to;
                float scale = 2.0f;
                to = &offset;
                from = &origin;
                attacker = args.who = boss_player_index;
                effect_delayed_beam_spawn_attack4(args.who, attacker, from, to, scale);
            }
            matrix_extract_translation_vec3(obj->position, &delta.x);
            player_voice_play_at((int)player, 42, &origin.x);
            obj->duration = 60;
            obj->substate++;
        }
    case 3:
        if (--obj->duration <= 0) {
            obj->duration = 120;
            obj->substate++;
        }
        break;
    case 4:
        if (logic->dir >= 0)
            (player->bones + 8)->yaw += 91;
        else
            (player->bones + 8)->yaw -= 91;
        if (--obj->duration <= 0)
            effect_set_mode_timer(obj, 3, 0);
        break;
    }
done:
    return;
}

void effect_beam_finish_blink(EffectState *obj)
{
    Vec3 origin;
    switch (obj->substate) {
    case 0:
        obj->duration = 60;
        effect_init_variant_masks(obj, 1);
        matrix_extract_translation_vec3(obj->position, &origin.x);
        player_voice_play_at((int)&player_table[obj->player], 3, &origin.x);
        obj->substate++;
    case 1:
        obj->visible = (obj->duration & 4) >> 1 >> 1;
        if (--obj->duration <= 0) {
            player_init_health_for_stage_tier(obj, 7);
            obj->flash_timer = 0;
            effect_set_mode_timer(obj, 1, 300);
        }
        break;
    }
}

void effect_beam_transition_tick(EffectState *obj)
{
    switch (obj->phase) {
    case 0:
        if (!player_table_present[obj->player * 0x3938]) {
            obj->visible = 0;
            return;
        } else {
            obj->phase++;
        }
        obj->state = 0;
        obj->visible = 1;
        obj->flag_26 = 1;
        effect_set_mode_timer(obj, 3, 0);
    case 1:
        effect_hit_flash_tick(obj);
        switch (obj->state) {
        case 0:
            effect_set_mode_timer(obj, 3, 0);
            break;
        case 1:
            effect_mode_wait_hidden(obj);
            break;
        case 2:
            effect_mode_blink_in(obj);
            break;
        case 3:
            effect_beam_wait_for_charge(obj);
            break;
        case 5:
            effect_beam_finish_blink(obj);
            break;
        case 4:
            effect_beam_aim_and_fire(obj);
            break;
        }
        break;
    }
}
