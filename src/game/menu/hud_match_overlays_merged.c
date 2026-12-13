/* @unit 0c156a24-0c1575d4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_main_state.h"
#include "ps2_select.h"
extern GameState game_state;
typedef struct {
    char pad0000[2];
    signed char character;
    char pad0003[352 - 3];
    float health;
    char pad0164[0x3714 - 356];
    signed char present;
    char pad3715[0x3938 - 0x3715];
} Player;
extern Player player_table[];
extern int hud_model_bank;
/* ---- section 1: sec1.c ---- */
#define Obj s1_Obj
#define Object s1_Object
#define kind s1_kind
/* Player overlay groups and short-lived radial effects. */
typedef unsigned char Object;
typedef struct Obj {
    signed char kind;
    signed char id;
    signed char player;
    char pad3;
    union {
        int callback;
        struct {
            char skip[2];
            short flags;
        } at;
    } head;
    char pad8[32];
    float f40, f44, f48;
    char pad52[12];
    float f64, f68, f72;
    char pad76[32];
    float f108, f112, f116;
    char pad120[49];
    signed char mark;
    char pad170[2];
    short mode;
    char pad174[22];
    struct Obj *child0;
    struct Obj *child1;
} Obj;
extern void *object_create_with_initializer();
extern int model_bank_bind_single_part();
extern void hud_slot_count_meter_update();
extern void object_destroy_and_unlink();
extern void hud_spawn_player_portrait_health_bar();
extern void hud_spawn_player_model_layers();
extern void hud_spawn_player_status_panel();
extern void matrix_copy_or_load();
extern void vector3_add();
extern int rand();
extern float math_cos_angle16();
extern float math_sin_angle16();
extern void interp_vec3_linear();
extern void interp_float4_linear();

/* manual: initialize a two-child overlay with a position selected by the display slot. */
void hud_spawn_slot_count_meter(int player, int slot)
{
    Obj *e;
    Obj *p;
    float x;
    if ((e = object_create_with_initializer(8, 0, 2)) != 0) {
        e->head.callback = (int)hud_slot_count_meter_update;
        e->id = -1;
        e->player = player;
        e->f40 /= 320.0f;
        e->f44 /= 320.0f;
        e->f48 = -2.0f;
        e->f64 = e->f68 = 0.003125f;
        e->f72 = 1.5625e-9f;
        e->mode = 31;
        e->mark = 33;
        p = e->child0;
        model_bank_bind_single_part(p, 2, 22, hud_model_bank);
        p->kind = 1;
        p->head.at.flags = 31;
        x = -302.0f + 159.0f * (float)slot;
        p->f108 = x;
        p->f112 = -156.0f;
        p->f116 = -20000.0f;
        p = e->child1;
        model_bank_bind_single_part(p, 3, 22, hud_model_bank);
        p->kind = 1;
        p->head.at.flags = 31;
        p->f108 = x;
        p->f112 = -156.0f;
        p->f116 = -30000.0f;
    }
}

/* manual: build a four-child overlay, using the player's signed character byte twice. */
void hud_spawn_player_portrait_layers(int player);

/* manual: initialize the three fixed-position layers of a player overlay. */
void hud_spawn_fixed_overlay_layers(int player);

/* manual: compact active players into slots in special mode, retaining the last special player. */
void hud_spawn_match_overlays(void);

/* manual: map each child to a player bone matrix and load one of the twenty-byte presets. */
void effect_spawn_player_model_overlay(int player, int preset);

/* manual: randomize a radial child velocity while preserving the degree-to-angle rounding order. */
void effect_spawn_radial_drift(int player, Vec3 *position);

/* manual: initialize and interpolate scale and color over four signed frame windows, then retire. */
void effect_tick_burst_scale_color(Object *e);

/* manual: create a radial burst and add the computed velocity to its initial position. */
void effect_spawn_radial_offset_spark(Vec3 *position);
#undef Obj
#undef Object
#undef kind

/* ---- section 2: sec2.c ---- */
#define Model s2_Model
#define Obj s2_Obj
#define PlayerValue s2_PlayerValue

typedef ModelPart Model;

typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    Model *models[16];
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};


typedef PlayerValueColumn PlayerValue;

extern PlayerValue data_0c5325f8[];
extern void object_destroy_and_unlink();

/* Angle words wrap at 32 bits. Use the signed field's corresponding unsigned type. */
#define ANGLE_WORD(angle) (*(unsigned int *)&(angle))

/*
 * The variant-based timer presets in phases 0, 2 and 6 are replaced by
 * fixed timings. The ROM still evaluates each original preset, as in
 * the sibling portrait-name animation.
 */
void hud_tick_portrait_layers(Obj *e)
{
    switch ((unsigned int)e->phase) {
    case 0:
        if (game_state.stage == 6) {
            if (!game_state.position_set) {
                e->enabled = 0;
                return;
            }
        }
        e->enabled = 1;
        ANGLE_WORD(e->models[0]->rotation.y) -= 0x4000;
        ANGLE_WORD(e->models[1]->rotation.y) -= 0x4000;
        e->models[2]->scale.x = 0.0f;
        e->models[3]->active = 0;
        e->models[3]->scale.x = 5.0f;
        e->models[3]->scale.y = 5.0f;
        e->timer = (e->variant * 12) + 1;
        e->timer = 25;
        ++e->phase;
        break;
    case 1:
        if ((--e->timer) == 0) {
            e->enabled = 1;
            e->timer = 15;
            ++e->phase;
        }
        break;
    case 2:
        ANGLE_WORD(e->models[0]->rotation.y) += 0x444;
        ANGLE_WORD(e->models[1]->rotation.y) += 0x444;
        if ((--e->timer) == 0) {
            e->timer = 45 - (e->variant * 12);
            e->timer = 21;
            ++e->phase;
        }
        break;
    case 3:
        if ((--e->timer) == 0) {
            e->timer = 20;
            ++e->phase;
        }
        break;
    case 4:
        e->models[0]->scale.x -= 0.005f;
        e->models[0]->scale.y += 0.005f;
        e->models[1]->scale.x -= 0.005f;
        e->models[1]->scale.y += 0.005f;
        if (!(--e->timer)) {
            e->timer = 50;
            ++e->phase;
        }
        break;
    case 5:
        e->models[0]->scale.x += 0.006f;
        e->models[0]->scale.y -= 0.002f;
        e->models[1]->scale.x += 0.006f;
        e->models[1]->scale.y -= 0.002f;
        if ((--e->timer) == 0) {
            e->timer = 40;
            ++e->phase;
        }
        break;
    case 6:
        e->models[0]->scale.x -= 0.005f;
        e->models[1]->scale.x -= 0.005f;
        if ((--e->timer) == 0) {
            e->timer = (e->variant * 10) + 1;
            e->timer = 21;
            ++e->phase;
        }
        break;
    case 7:
        if ((--e->timer) == 0) {
            e->timer = 10;
            ++e->phase;
        }
        break;
    case 8:
        e->models[2]->scale.x += 0.1f;
        if ((--e->timer) == 0) {
            e->timer = 40;
            ++e->phase;
        }
        break;
    case 9:
        if ((--e->timer) == 0) {
            e->timer = 10;
            ++e->phase;
        }
        break;
    case 10:
        if ((--e->timer) == 0) {
            e->models[0]->flags = 1;
            e->models[1]->flags = 1;
            e->models[2]->flags = 1;
            ++e->phase;
        }
        break;
    case 11:
        if (data_0c5325f8[e->variant].value > 0.0f) {
            e->models[3]->active = 0;
            e->models[3]->scale.x = 5.0f;
            e->models[3]->scale.y = 5.0f;
        } else {
            e->models[3]->active = 1;
            if (e->models[3]->scale.x > 1.0f) {
                e->models[3]->scale.x -= 0.1f;
                e->models[3]->scale.y -= 0.1f;
            }
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
#undef Model
#undef Obj
#undef PlayerValue

/* ---- section 3: sec3.c ---- */
#define Obj s3_Obj
#define kind s3_kind
typedef struct Obj {
    signed char kind;
    signed char id;
    signed char player;
    char pad3;
    union {
        int callback;
        struct {
            char skip[2];
            short flags;
        } at;
    } head;
    char pad8[32];
    float f40, f44, f48;
    char pad52[12];
    float f64, f68, f72;
    char pad76[32];
    float f108, f112, f116;
    char pad120[49];
    signed char mark;
    char pad170[2];
    short mode;
    char pad174[22];
    struct Obj *child0;
    struct Obj *child1;
    struct Obj *child2;
    struct Obj *child3;
} Obj;
extern void *object_create_with_initializer();
extern int model_bank_bind_single_part();
extern void hud_tick_portrait_layers();
void hud_spawn_player_portrait_layers(int player)
{
    Obj *e, *p;
    if ((e = object_create_with_initializer(8, 0, 4)) != 0) {
        e->head.callback = (int)hud_tick_portrait_layers;
        e->id = -1;
        e->player = player;
        e->f40 /= 320.0f;
        e->f44 /= 320.0f;
        e->f48 = -2.0f;
        e->f64 = e->f68 = 0.003125f;
        e->f72 = 1.5625e-9f;
        e->mode = 31;
        e->mark = 33;
        p = e->child0;
        model_bank_bind_single_part(p, 12, 20, hud_model_bank);
        p->kind = 1;
        p->head.at.flags = 31;
        p->f108 = 38.0f;
        p->f112 = -192.0f;
        p = e->child1;
        model_bank_bind_single_part(p, player_table[player].character, 19, hud_model_bank);
        p->kind = 1;
        p->head.at.flags = 31;
        p->f108 = 38.0f;
        p->f112 = -192.0f;
        p->f116 = 10000.0f;
        p = e->child2;
        model_bank_bind_single_part(p, player_table[player].character, 18, hud_model_bank);
        p->kind = 1;
        p->head.at.flags = 31;
        p->f108 = 38.0f;
        p->f112 = -217.0f;
        p->f116 = 10000.0f;
        p = e->child3;
        model_bank_bind_single_part(p, 6, 21, hud_model_bank);
        p->kind = 1;
        p->head.at.flags = 31;
        p->f108 = 38.0f;
        p->f112 = -192.0f;
        p->f116 = 40000.0f;
    }
}
#undef Obj
#undef kind

/* ---- section 4: sec4.c ---- */
#define Hud s4_Hud
#define Sprite s4_Sprite
/* Fixed HUD layers: animate the entrance and update the damage/healing trails. */
typedef ModelPart Sprite;

typedef struct {
    char pad00[2];
    signed char player;
    char pad03[20 - 3];
    signed char phase;
    char pad15[28 - 21];
    short timer;
    char pad1e[168 - 30];
    signed char enabled;
    char pada9[196 - 169];
    Sprite *models[16];
} Hud;


extern float hud_health_change_delay[4]; /* Delay before the trail starts moving. */
extern float hud_health_last_seen[4]; /* Most recently observed health. */
extern float hud_health_trailing[4]; /* Interpolated health. */
extern float hud_health_before_change[4]; /* Health before the change. */
extern float hud_health_front_bar[4]; /* Front layer. */
extern float hud_health_back_bar[4]; /* Back layer. */
extern float hud_health_bar[4];
extern void object_destroy_and_unlink();

void hud_tick_fixed_overlay_health(Hud *o)
{
    switch (o->phase) {
    case 0:
        if (game_state.stage == 6 && game_state.position_set == 0) {
            o->enabled = 0;
            return;
        }
        o->enabled = 1;
        o->models[0]->scale.x = 0.0f;
        o->models[1]->scale.x = 0.0f;
        o->models[2]->scale.x = 0.0f;
        o->timer = 60;
        o->phase++;
        return;

    case 1:
        if (--o->timer != 0)
            return;
        o->enabled = 1;
        o->timer = 100;
        o->phase++;
        return;

    case 2:
        o->models[0]->scale.x += 0.01f;
        o->models[1]->scale.x += 0.01f;
        o->models[2]->scale.x += 0.01f;
        if (--o->timer != 0)
            return;
        o->models[0]->scale.x = 1.0f;
        o->models[1]->scale.x = 1.0f;
        o->models[2]->scale.x = 1.0f;
        hud_health_change_delay[o->player] = 0.0f;
        hud_health_last_seen[o->player] = player_table[o->player].health;
        hud_health_trailing[o->player] = player_table[o->player].health;
        hud_health_before_change[o->player] = player_table[o->player].health;
        hud_health_front_bar[o->player] = player_table[o->player].health;
        hud_health_back_bar[o->player] = player_table[o->player].health;
        hud_health_bar[o->player] = player_table[o->player].health;
        o->models[0]->flags = 1;
        o->phase++;
        return;

    case 3:
        if (hud_health_last_seen[o->player] != player_table[o->player].health) {
            hud_health_change_delay[o->player] = 60.0f;
            if (hud_health_last_seen[o->player] > player_table[o->player].health) {
                hud_health_before_change[o->player] = hud_health_last_seen[o->player];
                hud_health_trailing[o->player] = hud_health_last_seen[o->player];
                hud_health_last_seen[o->player] = player_table[o->player].health;
                hud_health_front_bar[o->player] = hud_health_last_seen[o->player];
                hud_health_back_bar[o->player] = hud_health_trailing[o->player];
                hud_health_bar[o->player] = hud_health_last_seen[o->player];
            }
            if (hud_health_last_seen[o->player] < player_table[o->player].health) {
                hud_health_before_change[o->player] = hud_health_last_seen[o->player];
                hud_health_trailing[o->player] = hud_health_last_seen[o->player];
                hud_health_last_seen[o->player] = player_table[o->player].health;
                hud_health_front_bar[o->player] = hud_health_trailing[o->player];
                hud_health_back_bar[o->player] = hud_health_trailing[o->player];
                hud_health_bar[o->player] = hud_health_last_seen[o->player];
            }
        }

        if (hud_health_change_delay[o->player] > 0.0f) {
            hud_health_change_delay[o->player]--;
        } else if (hud_health_trailing[o->player] != hud_health_last_seen[o->player]) {
            if (hud_health_last_seen[o->player] < hud_health_before_change[o->player]) {
                if (hud_health_trailing[o->player] < hud_health_last_seen[o->player] + 3.0f)
                    hud_health_trailing[o->player] = hud_health_last_seen[o->player];
                else
                    hud_health_trailing[o->player] -= 3.0f;
                hud_health_back_bar[o->player] = hud_health_trailing[o->player];
            }
            if (hud_health_last_seen[o->player] > hud_health_before_change[o->player]) {
                if (hud_health_trailing[o->player] > hud_health_last_seen[o->player] + (-3.0f))
                    hud_health_trailing[o->player] = hud_health_last_seen[o->player];
                else
                    hud_health_trailing[o->player] += 3.0f;
                hud_health_front_bar[o->player] = hud_health_trailing[o->player];
            }
        }
        o->models[1]->scale.x = hud_health_front_bar[o->player] * 0.885f / 1000.0f + 0.115f;
        o->models[2]->scale.x = hud_health_back_bar[o->player] * 0.885f / 1000.0f + 0.115f;
        break;

    default:
        object_destroy_and_unlink(o);
    }
}
#undef Hud
#undef Sprite

/* ---- section 5: sec5.c ---- */
#define Obj s5_Obj
#define Object s5_Object
#define kind s5_kind
typedef unsigned char Object;
typedef struct Obj {
    signed char kind;
    signed char id;
    signed char player;
    char pad3;
    union {
        int callback;
        struct {
            char skip[2];
            short flags;
        } at;
    } head;
    char pad8[32];
    float f40, f44, f48;
    char pad52[12];
    float f64, f68, f72;
    char pad76[32];
    float f108, f112, f116;
    char pad120[49];
    signed char mark;
    char pad170[2];
    short mode;
    char pad174[22];
    struct Obj *child0;
    struct Obj *child1;
    struct Obj *child2;
} Obj;
extern void *object_create_with_initializer();
extern int model_bank_bind_single_part();
extern void hud_tick_fixed_overlay_health();
void hud_spawn_fixed_overlay_layers(int player)
{
    Obj *e, *p;
    if ((e = object_create_with_initializer(8, 0, 3)) != 0) {
        e->head.callback = (int)hud_tick_fixed_overlay_health;
        e->id = -1;
        e->player = player;
        e->f40 /= 320.0f;
        e->f44 /= 320.0f;
        e->f48 = -2.0f;
        e->f64 = e->f68 = 0.003125f;
        e->f72 = 1.5625e-9f;
        e->mode = 31;
        e->mark = 33;
        p = e->child0;
        model_bank_bind_single_part(p, 13, 20, hud_model_bank);
        p->kind = 1;
        p->head.at.flags = 31;
        {
            float x = 38.0f;
            p->f108 = x;
            p->f112 = -181.0f;
            p->f116 = -100000.0f;
            p = e->child1;
            model_bank_bind_single_part(p, 10, 16, hud_model_bank);
            p->kind = 1;
            p->head.at.flags = 31;
            p->f108 = x;
            p->f112 = -181.0f;
            p->f116 = -200000.0f;
            p = e->child2;
            model_bank_bind_single_part(p, 11, 16, hud_model_bank);
            p->kind = 1;
            p->head.at.flags = 31;
            p->f108 = x;
            p->f112 = -181.0f;
            p->f116 = -300000.0f;
        }
    }
}
#undef Obj
#undef Object
#undef kind

/* ---- section 6 ---- */

extern signed char boss_battle_kind;
extern void hud_spawn_player_portrait_health_bar();
extern void hud_spawn_player_model_layers();
extern void hud_spawn_player_status_panel();

void hud_spawn_match_overlays(void)
{
    int i, slot, k, c;
    int zero = 0;
    if (boss_battle_kind) {
        slot = zero;
        i = zero;
    next_player:
        if (player_table[i].present) {
            c = player_table[i].character;
            if (c != 12 && c != 13) {
                hud_spawn_player_portrait_health_bar(i, slot);
                hud_spawn_player_model_layers(i, slot);
                hud_spawn_player_status_panel(i, slot);
                hud_spawn_slot_count_meter(i, slot);
                slot++;
            }
        }
        i++;
        if (i < 4)
            goto next_player;
        k = zero;
        do {
            c = player_table[k].character;
            if (c == 12 || c == 13) {
                slot = k;
            }
        } while (++k < 4);
        hud_spawn_player_portrait_layers(slot);
        hud_spawn_fixed_overlay_layers(slot);
    } else {
        i = zero;
    next_present:
        if (player_table[i].present) {
            hud_spawn_player_portrait_health_bar(i, i);
            hud_spawn_player_model_layers(i, i);
            hud_spawn_player_status_panel(i, i);
            hud_spawn_slot_count_meter(i, i);
        }
        if (++i < 4)
            goto next_present;
    }
}
