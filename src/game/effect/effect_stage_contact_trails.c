/* @unit 0c1629b0-0c162daa @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Effect object creation and player-attached effect updates. */
typedef unsigned char u8;
#define B(a) (*(u8 *)(a))
#define S(a) (*(signed char *)(a))
#define H(a) (*(short *)(a))
#define W(a) (*(int *)(a))
#define F(a) (*(float *)(a))
#define V(a) (*(Vec3 *)(a))
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(int, int, int);
extern int model_bank_bind_single_part(int, int, int, int);
extern int model_bank_bind_part_origin(int, int, int, int);
extern void matrix_extract_translation_vec3(int, int);
extern void matrix_extract_origin_thunk(int, int);
extern void effect_owner_tether_chain_tick(int);
extern void actor_select_default_animation(int, int);
extern void actor_select_common_animation(int, int);
extern void actor_select_stage_animation(int, int);
extern void collision_body_config_set(int, signed char, signed char, signed char, short, short,
                                      short, short);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void object_destroy_and_unlink(char *);
extern void vector3_normalize_in_place(Vec3 *);
void effect_owner_reach_trail_tick(int);

/* manual: allocate the effect and initialize its two child objects and player attachment. */
int effect_owner_tether_chain_spawn(int parent);

/* manual: initialize the three effect variants, preserving their different child flags and scales. */
int effect_owner_reach_trail_spawn(int parent, int kind);

/* manual: build a moving effect from its definition, position and angle vector. */
int effect_launch_configured_projectile(int player, int pos, int angles, int def);

/* manual: decode five-byte definitions and initialize either one model or a child model list. */
int effect_spawn_table_model_set(int player, int index);

extern void smoke_puff_spawn_rgb_single(void *, float, float, float, float);
extern float math_signed_sqrt(float);
extern int math_atan2_angle16(float, float);
extern int math_atan_angle16(float);
extern int collision_region_find_by_kind(void *, int);
extern int effect_spawn_at_position(int, void *);
extern void effect_spawn_audible_puff(int, void *, int, float);
extern void player_sfx_play(int, int);
extern void vector3_add(void *, void *, void *);
extern int object_pool_free_count;
extern signed char current_stage;
#define ACTIVE object_pool_free_count

typedef struct {
    char pad0[6];
    short flags;
    char pad8[108];
    float z;
    char pad78[12];
    Vec3 scale;
} TrailChild;
typedef struct Trail {
    char pad0;
    signed char player;
    char pad02[2];
    void (*tick)(struct Trail *);
    char pad08[12];
    signed char state, mode;
    char pad16[6];
    short life, delay, growth, gravity_delay;
    char pad24[4];
    Vec3 position;
    int pitch, heading, roll;
    Vec3 scale;
    Vec3 velocity;
    char pad58[4];
    float gravity, particle_scale;
    char pad64[68];
    unsigned char visible;
    signed char priority;
    char padaa[2];
    short flags;
    char padae[18];
    int part_count;
    TrailChild *parts[8];
    char pade4[302 - 228];
    short marker;
    char pad130;
    unsigned char contact_left, contact_right;
    char pad133[721];
    int hit;
} Trail;
extern Trail *object_create_with_initializer(int, int, int);
/* manual: choose the stage-specific definition and apply all child and motion parameters. */
void effect_tick_gravity_contact_trail(Trail *p)
{
    float one = 1.0f;
    float step;
    float a, b, d;
    switch (p->state) {
    case 0:
        ++p->state;
        p->visible = 1;
        a = p->velocity.x;
        b = p->velocity.z;
        d = math_signed_sqrt(a * a + b * b);
        p->heading = math_atan2_angle16(p->velocity.x, p->velocity.z);
        p->pitch = math_atan_angle16(p->velocity.y / d);
        switch (p->mode) {
        case 0:
            p->delay = 15;
            p->life = 120;
            break;
        case 1:
            p->delay = 15;
            p->life = 60;
            p->growth = 0;
            smoke_puff_spawn_rgb_single(&p->position, one, one, one, one);
            p->parts[1]->z = -16.5f;
            p->parts[1]->scale.z = 0.0f;
            break;
        }
    case 1:
        if (p->delay != 0) {
            --p->delay;
            if (p->delay == 0)
                p->marker = 240;
        }
        if (--p->life <= 0)
            goto kill;
        step = 0.2f;
        switch (p->mode) {
        case 0:
            if (collision_region_find_by_kind(p, 2)) {
                effect_spawn_at_position(10, &p->position);
                goto kill;
            }
            if (p->contact_left || p->contact_right || p->hit) {
                effect_spawn_audible_puff(p->player, &p->position, 2, step);
                goto kill;
            }
            if (p->life % 12 == 0 && ACTIVE > 20)
                smoke_puff_spawn_rgb_single(&p->position, one, one, one, p->particle_scale);
            if (p->gravity_delay != 0) {
                --p->gravity_delay;
            } else {
                p->velocity.y -= p->gravity;
                b = p->velocity.x;
                {
                    float z = p->velocity.z;
                    a = z;
                    d = math_signed_sqrt(b * b + a * a);
                }
                p->heading = math_atan2_angle16(p->velocity.x, p->velocity.z);
                if (d == 0.0f)
                    d = 1e-5f;
                p->pitch = math_atan_angle16(-p->velocity.y / d);
                break;
            }
            break;
        case 1:
            if (p->contact_left || p->contact_right)
                goto kill;
            if (!p->hit)
                goto grow;
            player_sfx_play(p->player, 75);
            smoke_puff_spawn_rgb_single(&p->position, one, one, one, 2.0f);
        kill:
            object_destroy_and_unlink((char *)p);
            return;
        grow:
            if (++p->growth <= 10)
                p->parts[1]->scale.z += step;
            break;
        default:
            return;
        }
        goto move;
    move:
        vector3_add(&p->position, &p->position, &p->velocity);
        return;
    }
}

typedef struct {
    int *resource;
    int model, collision, animation_kind, animation, mode, gravity_delay;
    float gravity, scale, part_scale, particle_scale;
} TrailDef;

typedef struct {
    TrailDef *stage[10];
} TrailDefTable;
extern TrailDefTable trail_stage_definitions;

void effect_spawn_stage_contact_trail(int player, int index, const Vec3 *position,
                                      const Vec3 *velocity)
{
    TrailDef *def;
    Trail *obj;
    TrailChild *part;
    int resource, model, i, count;
    def = &trail_stage_definitions.stage[current_stage][index];
    resource = *def->resource;
    model = def->model;
    if ((obj = object_create_with_initializer(1, 0, model_bank_get_part_count(model, resource))) ==
        0)
        return;
    model_bank_bind_object_parts((int)obj, model, resource);
    obj->tick = effect_tick_gravity_contact_trail;
    obj->player = player;
    obj->mode = def->mode;
    obj->flags = 15;
    obj->priority = 33;
    if (def->animation_kind == 0)
        actor_select_common_animation((int)obj, def->animation);
    else
        actor_select_stage_animation((int)obj, def->animation);
    collision_body_config_set((int)obj, 3, def->collision, 1, 256, ~(1 << player), ~(1 << player),
                              0);
    obj->position = *position;
    obj->velocity = *velocity;
    obj->scale.x = obj->scale.y = obj->scale.z = def->scale;
    obj->gravity = def->gravity;
    obj->particle_scale = def->particle_scale;
    obj->gravity_delay = def->gravity_delay;
    for (i = 0; i < obj->part_count; ++i) {
        part = obj->parts[i];
        part->flags = 31;
        part->scale.x = part->scale.y = part->scale.z = def->part_scale;
    }
}

/* manual: preserve the variant state machines, animation timers and player-bone interpolation. */
void effect_owner_reach_trail_tick(int obj);

/* from src/game_c1629b0.c */
extern int effect_model_bank;
#define RES effect_model_bank
extern void smoke_puff_spawn_rgb_single(void *, float, float, float, float);
extern float math_signed_sqrt(float);
extern int math_atan2_angle16(float, float);
extern int math_atan_angle16(float);
extern int collision_region_find_by_kind(void *, int);
extern int effect_spawn_at_position(int, void *);
extern void effect_spawn_audible_puff(int, void *, int, float);
extern void effect_spawn_silent_puff(int, void *, int, float);
extern void player_sfx_play(int, int);
extern void vector3_add(void *, void *, void *);
extern void vector3_subtract(void *, void *, void *);
extern float vector3_normalize_and_get_length(void *);
extern float vector3_dot_product(void *, void *);
extern void audio_play_default_positioned_effect(int, void *);
extern void audio_play_positioned_effect(int, void *);
extern int rand(void);
extern void effect_frame_cycle_init(char *, int, int);
extern void interp_vec3_linear(void *, const void *, const void *, int, int, int);
extern void interp_float4_linear(void *, const void *, const void *, int, int, int);
extern void effect_variant_burst_tick(char *);
void effect_tick_growing_pulse(char *);

void effect_tick_path_tracking_shot(char *p);
extern void effect_tick_reverse_hit_projectile(char *p);
void effect_expand_projectile_puff(char *p);
void effect_spawn_projectile_pulse(Vec3 *pos, int angle, int pl, int k);
void effect_tick_growing_pulse(char *p);
void effect_variant_burst_spawn(Vec3 *pos, char kind, int pl);
extern void effect_masked_pair_envelope_tick(char *p);
