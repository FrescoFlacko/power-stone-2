/* @unit 0c143ff0-0c1446d8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    signed char visible;
    char pad01[5];
    unsigned short flags;
    char pad08[16];
    Vec3 color;
    char pad24[4];
    float matrix[16];
    void *anchor;
} Part;
typedef struct {
    Part part;
    char pad6c[36];
} Limb;

typedef struct {
    char pad00[168];
    signed char visible;
    char pada9[124];
    signed char animation;
    char pad126[66];
    float height;
    char pad16c[0x3714 - 0x16c];
    signed char attached, mode;
} Owner;

typedef struct {
    char pad00[0xc4];
    Part *parts[16];
    char pad104[0x468 - 0x104];
    Limb limbs[8];
    char tail[0x3938 - 0x8e8];
} Player;

typedef struct Effect Effect;
struct Effect {
    char pad00;
    signed char player, variant;
    char pad03;
    void (*tick)(Effect *);
    char pad08[8];
    Owner *owner;
    signed char phase;
    char pad15[6];
    signed char charge_level;
    short animation;
    char pad1e[8];
    signed char active;
    char pad27;
    Vec3 position;
    char pad34[12];
    Vec3 scale;
    char pad4c[24];
    float matrix[16];
    void *anchor;
    signed char visible, priority;
    char padaa[2];
    short render_flags;
    char padae[22];
    Part *parts[16];
    char pad104[0x128 - 0x104];
    short mask, exclude[2], complement;
    signed char flash;
    char pad131;
    signed char charge_pending;
    char pad133[45];
    float charge;
    char pad164[0x41c - 0x164];
    float previous_charge;
};

typedef struct {
    int level[3][2][2];
    int anchor[2];
} OrbitProfile;

extern OrbitProfile effect_orbit_profiles[];
extern Player player_table[];
extern Vec3 effect_orbit_collision_configs[];
extern void collision_body_config_copy(Effect *, Vec3 *);
extern void vec3_transform_vector_with_matrix(Vec3 *, void *);
extern void matrix_extract_translation_vec3(void *, Vec3 *);
extern void player_voice_play_at(Player *, int, Vec3 *);
extern void camera_all_slots_start_shake(int, int, int, int, int);
extern void smoke_puff_spawn_double_fixed_ring(Vec3 *, float);
extern void player_init_health_for_stage_tier(Effect *, int);
extern int player_check_active_slot_status(void);
extern float player_apply_scaled_action_damage(Effect *, int, float);
extern void effect_spark_ring_spawn(Effect *, Vec3 *, int);
extern void turret_spawn_for_owner(Effect *, int);
extern void actor_select_player_animation(Effect *, int);
extern void effect_spawn_four_rotated_models(int, Vec3 *);
extern Effect *object_create_with_initializer(int, int, int);
void effect_orbit_tick(Effect *);

#define PLAYER(effect) (&player_table[(effect)->player])

void effect_orbit_bind_part_anchors(Effect *effect, int variant)
{
    OrbitProfile *profile = &effect_orbit_profiles[variant];
    int index;
    for (index = 0; index < 2; index++) {
        Part *dst = effect->parts[index];
        dst->anchor = PLAYER(effect)->parts[profile->anchor[index]]->matrix;
    }
}

void effect_orbit_set_level_visibility(Effect *effect, int variant, int level)
{
    OrbitProfile *profile = &effect_orbit_profiles[variant];
    int row, index;
    for (row = 0; row < 3; row++) {
        for (index = 0; index < 2; index++) {
            int *b = profile->level[row][index];
            if (*b >= 0) {
                Part *part;
                if (*b == 0) {
                    b++;
                    part = PLAYER(effect)->parts[*b];
                } else {
                    b++;
                    part = &PLAYER(effect)->limbs[*b].part;
                }
                if (row == level)
                    part->visible = 1;
                else
                    part->visible = 0;
            }
        }
    }
}

void effect_orbit_set_level_flash(Effect *effect, int variant, int level, int flash)
{
    OrbitProfile *profile = &effect_orbit_profiles[variant];
    int index;
    for (index = 0; index < 2; index++) {
        int *b = profile->level[level][index];
        if (*b >= 0) {
            Part *part;
            if (*b == 0) {
                b++;
                part = PLAYER(effect)->parts[*b];
            } else {
                b++;
                part = &PLAYER(effect)->limbs[*b].part;
            }
            if (flash) {
                part->flags |= 512;
                part->color.x = 1.0f;
                part->color.y = part->color.z = 0.3f;
            } else {
                part->flags &= 0xfdff;
            }
        }
    }
}

void effect_orbit_select_animation_mask(Effect *effect, int index)
{
    effect->animation = index;
    collision_body_config_copy(effect, &effect_orbit_collision_configs[index]);
    effect->mask = 1 << effect->player;
    effect->exclude[0] = effect->exclude[0] & ~(1 << effect->player);
    effect->exclude[1] = effect->exclude[1] & ~(1 << effect->player);
    effect->complement = ~(1 << effect->player);
}

void effect_orbit_update_charge_state(Effect *p)
{
    Vec3 v;
    float *m, d;
    m = &p->previous_charge;
    if (p->charge_pending != 0) {
        p->charge_pending = 0;
        if (player_check_active_slot_status())
            p->flash = 0;
        else
            p->flash = 10;
        switch (p->charge_level) {
        case 0:
            d = player_apply_scaled_action_damage(p, 1, *m - p->charge);
            p->charge = *m - d;
            if (p->charge <= 1000.0f) {
                p->charge_level = 1;
                p->flash = 0;
                effect_orbit_set_level_visibility(p, p->variant, 1);
                player_init_health_for_stage_tier(p, 2);
                p->charge += 1000.0f;
                matrix_extract_translation_vec3(p->parts[0]->matrix, &v);
                player_voice_play_at(PLAYER(p), 35, &v);
                player_voice_play_at(PLAYER(p), 10, &v);
                effect_spark_ring_spawn(p, &v, 0);
            }
            break;
        case 1:
            d = player_apply_scaled_action_damage(p, 2, *m - p->charge);
            p->charge = *m - d;
            if (p->charge <= 1000.0f) {
                p->phase = 2;
                p->charge_level = 2;
                p->flash = 0;
                effect_orbit_set_level_visibility(p, p->variant, 2);
                matrix_extract_translation_vec3(p->parts[0]->matrix, &v);
                player_voice_play_at(PLAYER(p), 36, &v);
                player_voice_play_at(PLAYER(p), 21, &v);
                effect_spark_ring_spawn(p, &v, 1);
            }
            break;
        case 2:
            break;
        }
    }
    *m = p->charge;
    if (p->flash > 0) {
        effect_orbit_set_level_flash(p, p->variant, p->charge_level, 1);
        p->flash--;
    } else {
        effect_orbit_set_level_flash(p, p->variant, p->charge_level, 0);
    }
}

void *effect_orbit_spawn(Effect *owner, int variant)
{
    Effect *effect;
    if ((effect = object_create_with_initializer(2, 0, 2)) != 0) {
        effect->tick = effect_orbit_tick;
        effect->player = owner->player;
        effect->variant = variant;
        effect->render_flags = 0x4010;
        effect->priority = owner->priority;
        effect->owner = (Owner *)owner;
        effect->scale.x = effect->scale.y = effect->scale.z = 1.0f;
        effect_orbit_set_level_visibility(effect, variant, 0);
        effect->anchor = owner->parts[effect_orbit_profiles[variant].anchor[0]]->matrix;
        effect_orbit_select_animation_mask(effect, 0);
        return effect;
    }
    return 0;
}

void effect_orbit_tick(Effect *p)
{
    Vec3 v;
    float *m;
    int n, snd;
    m = &p->previous_charge;
    switch (p->phase) {
    case 0:
        player_init_health_for_stage_tier(p, 1);
        p->charge += 1000.0f;
        *m = p->charge;
        p->charge_level = 0;
        p->active = 1;
        if (p->owner->attached == 0)
            break;
        p->visible = 1;
        turret_spawn_for_owner(p, p->variant);
        effect_orbit_bind_part_anchors(p, p->variant);
        p->phase++;
        /* fall through */
    case 1:
    case 2:
        p->visible = p->owner->visible;
        effect_orbit_update_charge_state(p);
        n = p->charge_level * 4;
        snd = 0;
        matrix_extract_translation_vec3(p->matrix, &p->position);
        if (p->owner->animation == p->variant + 1) {
            n += 1;
            snd = 1;
        } else if (p->owner->animation == 5) {
            n += 2;
        } else if (p->owner->animation == 6) {
            n += 3;
            snd = 2;
        } else if (p->owner->animation == 7) {
            n += 1;
            snd = 1;
        }
        if ((n == 0 || n == 4) && p->animation == n + 1) {
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 80.0f;
            vec3_transform_vector_with_matrix(&v, p->parts[1]->matrix);
            v.y = p->owner->height + 10.0f;
            if (p->owner->mode != 5) {
                smoke_puff_spawn_double_fixed_ring(&v, 5.0f);
                player_voice_play_at(PLAYER(p), 32, &v);
                camera_all_slots_start_shake(2, 20, 256, 30, 0);
            } else {
                smoke_puff_spawn_double_fixed_ring(&v, 3.0f);
                effect_spawn_four_rotated_models(p->player, &v);
            }
        }
        if (p->animation != n) {
            actor_select_player_animation(p, snd);
            effect_orbit_select_animation_mask(p, n);
        }
        break;
    }
}


void effect_orbit_reset_charge(Effect *effect)
{
    float *previous = &effect->previous_charge;
    effect->phase = 1;
    effect->charge_level = 0;
    effect_orbit_set_level_visibility(effect, effect->variant, 0);
    effect_orbit_select_animation_mask(effect, 2);
    player_init_health_for_stage_tier(effect, 1);
    effect->charge += 1000.0f;
    *previous = effect->charge;
}
