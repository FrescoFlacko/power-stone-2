/* @unit 0c13e90c-0c13f14c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"
#include "ps2_camera.h"
extern float effect_rising_homing_speeds[];
extern int effect_rising_homing_turn_rates[];
extern char effect_rising_homing_rise_frames[];
extern const int effect_rising_homing_track_frames[];
extern char effect_rising_homing_brake_frames[];


extern void *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_part_origin(char *, int, int, int);
extern void collision_body_config_set(char *, signed char, signed char, signed char, short, short,
                                      short, short);
extern void actor_select_player_animation(char *, int);
extern void matrix_load_extension_identity(void);
extern void matrix_rotate_xz_by_angle(int);
extern void matrix_transform_point_xyz(void *, void *);
extern void vector3_add_in_place(void *, void *);
extern int rand(void);
extern void player_voice_play(char *, int);
extern float math_sin_angle16(int);
extern void actor_track_target_yaw_pitch(char *, Vec3 *, int, float);
struct EffectInitializer;
extern void object_destroy_and_unlink(struct EffectInitializer *);
extern float math_cos_angle16(int);
extern void vector3_normalize_in_place(Vec3 *);
extern int player_effect_model_banks[];
extern int effect_rising_homing_orb_launch_params[][3];
extern int effect_rising_homing_orb_models[];
extern int effect_rising_homing_orb_delays[];
extern Vec3 effect_rising_homing_orb_offsets[];

typedef struct {
    signed char active;
    char pad01[5];
    short depth;
    char pad08[120];
    int yaw;
} EffectSprite;
typedef struct EffectInitializer {
    char pad00;
    signed char player, kind;
    char pad03;
    void (*update)(struct EffectInitializer *);
    char pad08[8];
    struct EffectInitializer *parent;
    signed char phase, motion_phase, homing_phase;
    char pad17[4];
    signed char menu_mode;
    short timer, homing_timer, sway_angle;
    char pad22[6];
    Vec3 position;
    int movement_x;
    int yaw;
    int movement_z;
    Vec3 scale;
    Vec3 velocity, acceleration;
    char pad64[168 - 100];
    signed char active, draw_mode;
    short layer, depth;
    char padae[22];
    EffectSprite *sprites[1];
    char padc8[98];
    short fade;
} EffectInitializer;
extern GamePlayer player_table[];
void effect_spawn_rising_homing_orb(EffectInitializer *p, int kind);
extern GameState game_state;
void effect_rising_homing_update(EffectInitializer *effect);
void effect_phase_countdown_update(EffectInitializer *effect);
void effect_scatter_particle_update(EffectInitializer *effect);
void effect_homing_scatter_spawn(EffectInitializer *parent, int yaw);
void effect_camera_offset_follower(EffectInitializer *effect);
void effect_spawn_camera_offset_follower(EffectInitializer *owner);

typedef struct {
    char pad00[52];
    Vec3 movement;
    char tail[14648 - 64];
} PlayerMotion;

void effect_spawn_rising_homing_orb(EffectInitializer *p, int kind)
{
    EffectInitializer *o;
    PlayerMotion *pl;
    if ((o = object_create_with_initializer(
             1, 0, model_bank_get_part_count(1, player_effect_model_banks[p->player]))) == 0)
        return;
    o->player = p->player;
    pl = &((PlayerMotion *)player_table)[o->player];
    o->update = effect_rising_homing_update;
    o->position = p->position;
    o->kind = kind;
    *(Vec3 *)&o->movement_x = pl->movement;
    o->parent = p;
    o->scale.x = o->scale.y = o->scale.z = 0.5f;
    o->active = 0;
    o->depth = 31;
    o->draw_mode = 33;
    model_bank_bind_part_origin((char *)o->sprites[0], effect_rising_homing_orb_models[o->kind], 1,
                                player_effect_model_banks[o->player]);
    o->sprites[0]->active = 1;
    o->sprites[0]->depth = 15;
    o->active = 1;
    collision_body_config_set((char *)o, 1, 51, 2, 256, ~(1 << o->player), 0, 0);
    actor_select_player_animation((char *)o, 100);
    matrix_load_extension_identity();
    matrix_rotate_xz_by_angle(o->yaw);
    matrix_transform_point_xyz(&effect_rising_homing_orb_offsets[o->kind], &o->position);
    vector3_add_in_place(&o->position, &p->position);
    o->movement_x = effect_rising_homing_orb_launch_params[o->kind][0];
    o->yaw += effect_rising_homing_orb_launch_params[o->kind][1];
    o->movement_z = effect_rising_homing_orb_launch_params[o->kind][2];
    o->timer = effect_rising_homing_orb_delays[o->kind];
    o->menu_mode = game_state.position_set;
    effect_spawn_camera_offset_follower(o);
}

void effect_rising_homing_update(EffectInitializer *effect)
{
    GamePlayer *pl = &player_table[effect->player];
    GameState *g = &game_state;
    int i;
    Vec3 v;

    if (g->stage == 1 && g->position_set == 2 && effect->menu_mode != g->position_set)
        goto expire;
    switch (effect->phase) {
    case 0:
        if (--effect->timer > 0)
            return;
        ++effect->phase;
        effect->velocity.y = 10.0f;
        effect->acceleration.y = 2.0f;
        for (i = 2; i != 0; --i)
            effect_homing_scatter_spawn(effect, (rand() % 16) * 4096);
        player_voice_play((char *)pl, 35);
        return;
    case 1:
        if (effect->scale.z < 1.0f) {
            effect->scale.x = effect->scale.y = (effect->scale.z += 0.01f);
        }
        switch (effect->motion_phase) {
        case 0:
            vector3_add_in_place(&effect->position, &effect->velocity);
            vector3_add_in_place(&effect->velocity, &effect->acceleration);
            if (!(effect->parent->position.y + 200.0f > effect->position.y)) {
                ++effect->motion_phase;
                effect->timer = ((int *)effect_rising_homing_rise_frames)[effect->kind];
                effect->velocity.y = effect->acceleration.y = 0.0f;
            }
            goto check_player;
        case 1:
            effect->position.y += math_sin_angle16(effect->sway_angle) * 10.0f;
            effect->sway_angle += 3640;
            if (--effect->timer <= 0) {
                ++effect->motion_phase;
                effect->homing_phase = 0;
                effect->timer = 240;
                effect->homing_timer = effect_rising_homing_track_frames[effect->kind];
            }
        check_player:
            if (pl->action == 26)
                return;
        expire:
            effect->phase = 99;
            return;
        default:
            switch (effect->homing_phase) {
            case 0:
                if (--effect->homing_timer <= 0) {
                    ++effect->homing_phase;
                    effect->acceleration.x =
                        effect->velocity.x /
                        (float)((int *)effect_rising_homing_brake_frames)[effect->kind];
                    effect->acceleration.y =
                        effect->velocity.y /
                        (float)((int *)effect_rising_homing_brake_frames)[effect->kind];
                    effect->acceleration.z =
                        effect->velocity.z /
                        (float)((int *)effect_rising_homing_brake_frames)[effect->kind];
                } else {
                    int index, turn;
                    v = pl->aim;
                    v.y += 80.0f;
                    index = effect->kind;
                    turn = effect_rising_homing_turn_rates[index];
                    actor_track_target_yaw_pitch((char *)effect, &v, turn,
                                                 effect_rising_homing_speeds[index]);
                }
                break;
            case 1:
                break;
            }
            vector3_add_in_place(&effect->position, &effect->velocity);
            vector3_add_in_place(&effect->velocity, &effect->acceleration);
            if (--effect->timer <= 0)
                effect->phase = 2;
            return;
        }
    case 2:
        vector3_add_in_place(&effect->position, &effect->velocity);
        vector3_add_in_place(&effect->velocity, &effect->acceleration);
        if (effect->scale.z > 0.0f) {
            effect->scale.x = effect->scale.y = (effect->scale.z -= 0.1f);
        } else {
            effect->phase = 99;
            effect->active = 0;
            effect->fade = 0;
        }
        return;
    default:
        break;
    }
    object_destroy_and_unlink(effect);
}

void effect_phase_countdown_update(EffectInitializer *effect)
{
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->timer = 10;
        /* fall through */
    case 1:
        if (--effect->timer <= 0)
            ++effect->phase;
        break;
    default:
        object_destroy_and_unlink(effect);
    }
}

void effect_scatter_particle_update(EffectInitializer *effect)
{
    int r;
    float speed;
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->timer = 60;
        r = rand() % 20 + 5;
        if (r > 20)
            r = 20;
        effect->velocity.x = math_sin_angle16(effect->yaw) * (speed = (float)r);
        effect->velocity.z = math_cos_angle16(effect->yaw) * speed;
        effect->velocity.y = speed + 5.0f;
        effect->acceleration.y = -1.0f;
        /* fall through */
    case 1:
        vector3_add_in_place(&effect->position, &effect->velocity);
        vector3_add_in_place(&effect->velocity, &effect->acceleration);
        if (--effect->timer <= 0)
            effect->phase = 99;
        return;
    default:
        break;
    }
    object_destroy_and_unlink(effect);
}

void effect_homing_scatter_spawn(EffectInitializer *parent, int yaw)
{
    EffectInitializer *effect;
    if ((effect = object_create_with_initializer(5, 0, 1)) != 0) {
        effect->player = parent->player;
        effect->position = parent->position;
        effect->yaw = yaw;
        effect->kind = parent->kind;
        effect->update = effect_scatter_particle_update;
        effect->parent = parent;
        effect->scale = parent->scale;
        effect->active = 1;
        effect->depth = 49;
        effect->draw_mode = 33;
        model_bank_bind_part_origin((char *)effect->sprites[0], 0, 2,
                                    player_effect_model_banks[effect->player]);
        effect->sprites[0]->active = 1;
        effect->sprites[0]->depth = 15;
        effect->active = 1;
    }
}


extern CameraSlot camera_slots[];

void effect_camera_offset_follower(EffectInitializer *effect)
{
    Vec3 d;
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->timer = 1200;
        effect->active = 1;
        effect->depth = 49;
        effect->draw_mode = 33;
        model_bank_bind_part_origin((char *)effect->sprites[0], 0, 12,
                                    player_effect_model_banks[effect->player]);
        effect->sprites[0]->active = 1;
        effect->sprites[0]->depth = 15;
        /* fall through */
    case 1:
        if (effect->parent->phase >= 2 || --effect->timer <= 0) {
            object_destroy_and_unlink(effect);
            return;
        }
        {
            if (effect->parent->motion_phase > 1) {
                effect->scale.x = effect->parent->scale.x + 1.0f;
                effect->scale.y = effect->parent->scale.y + 1.0f;
                effect->scale.z = effect->parent->scale.z + 1.0f;
            } else {
                effect->scale.x = effect->scale.y = effect->scale.z = 0.0f;
            }
        }
        d.x = camera_slots[effect->player].look[1].x - effect->parent->position.x;
        d.y = camera_slots[effect->player].look[1].y - effect->parent->position.y;
        d.z = camera_slots[effect->player].look[1].z - effect->parent->position.z;
        vector3_normalize_in_place(&d);
        effect->position.x = effect->parent->position.x + 100.0f * d.x;
        effect->position.y = effect->parent->position.y + 100.0f * d.y;
        effect->position.z = effect->parent->position.z + 100.0f * d.z;
        effect->sprites[0]->yaw += 4551;
        break;
    default:
        object_destroy_and_unlink(effect);
        break;
    }
}

void effect_spawn_camera_offset_follower(EffectInitializer *owner)
{
    EffectInitializer *effect;
    if ((effect = object_create_with_initializer(5, 0, 1)) != 0) {
        effect->player = owner->player;
        effect->kind = owner->kind;
        effect->update = effect_camera_offset_follower;
        effect->parent = owner;
    }
}
