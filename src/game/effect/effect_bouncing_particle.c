/* @unit 0c14ce60-0c14cff8 @fill EE:00 */
#include "ps2_math.h"
/* Effect constructors and their per-frame state machines. */
typedef Vec3 Vec;
typedef struct {
    char pad0[1];
    signed char player;
    char pad2[18];
    signed char state;
    char pad21[6];
    signed char index;
    short life, bounces, timer;
    char pad34[6];
    Vec position;
    int rotation[3];
    float scale[3];
    Vec velocity, acceleration;
    char pad100[68];
    signed char visible;
    char pad169[129];
    short mask;
    char pad300[728];
    int collision;
} Effect;
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define W(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
extern char *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(char *);
extern int rand(void);
extern int model_bank_bind_single_part(char *, int, int, int);
extern void effect_offset_trail_puff_tick(char *);
extern void vec3_transform_vector_with_matrix(void *, void *);
extern void matrix_extract_origin_thunk(void *, void *);
extern void vector3_subtract(void *, void *, void *);
extern void vec3_scale_components(void *, float, float, float);
extern void effect_set_spinning_attachment_frame(int, char *, int, int);
extern void effect_set_damage_marker_collision(char *, int);
extern void effect_tick_damage_marker_flash(char *);
extern void vector3_add_in_place(void *, void *);
extern void actor_track_target_yaw_pitch(char *, Vec *, int, float);
extern void effect_wandering_model_angles(char *);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(char *, int, int);
extern void collision_body_config_set(char *, int, int, int, int, int, int, int);
extern void actor_select_player_animation(char *, int);
extern void audio_play_default_positioned_effect(int, void *);
extern int collision_body_rising(char *);
extern int collision_region_find_by_kind(char *, int);
extern int effect_spawn_at_position(int, Vec *);
extern void smoke_puff_spawn_oriented_ring(Vec *, float, float, float, float, float);
extern void player_env_cue_play_bank0(int, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
void effect_wandering_model_tick(char *);
void effect_update_bouncing_particle(char *);

/* manual: initialize and cycle four animation frames, retiring on parent state or lifetime. */
void effect_update_spinning_attachment(char *e);

/* manual: allocate a short-lived effect and transform its initial position and direction. */
void effect_spawn_offset_trail_puff(char *parent);

/* manual: attach a player-relative vector and switch an effect at parent animation thresholds. */
void effect_tick_player_damage_marker(char *e);

/* manual: run randomized acceleration stages, then home toward the saved player's raised position. */
void effect_wandering_model_tick(char *e);

/* manual: allocate the homing effect, copying parent transforms and installing its update handler. */
void effect_spawn_wandering_model(char *parent, int kind);

/* manual: integrate flying particles, bounce them up to three times, and expire their lifetime. */
extern unsigned int game_frame_counter;
void effect_update_bouncing_particle(char *e)
{
    Effect *effect = (Effect *)e;
    Vec *dst, *src;
    void (*integrate_vectors)(void *, void *);
    if (--effect->life <= 0)
        effect->state = 2;
    integrate_vectors = vector3_add_in_place;
    switch (effect->state) {
    case 0:
        effect->rotation[1] += 3094;
        effect->rotation[2] += 546;
        if (--effect->timer == 0)
            effect->mask = ~(1 << effect->player);
        if (effect->collision) {
            effect->velocity.y = 20;
            effect->acceleration.y = -2;
            effect->velocity.x = -effect->velocity.x / 5.0f;
            effect->velocity.z = -effect->velocity.z / 5.0f;
            if (effect->index % 2 == 0)
                audio_play_default_positioned_effect(46, &effect->position);
            effect->mask = 0;
            effect->life += rand() % 20;
            effect->bounces = 0;
            effect->state++;
        } else {
            src = &effect->velocity;
            dst = &effect->position;
            goto integrate;
        }
        break;
    case 1:
        effect->visible = game_frame_counter & 2;
        effect->rotation[1] += 5461;
        if (effect->velocity.y < 0 && collision_body_rising((char *)effect)) {
            if (collision_region_find_by_kind((char *)effect, 2)) {
                effect->state++;
                break;
            }
            effect->velocity.y *= -0.7f;
            if (++effect->bounces > 2) {
                effect->state++;
                break;
            }
        }
        integrate_vectors(&effect->position, &effect->velocity);
        src = &effect->acceleration;
        dst = &effect->velocity;
    integrate:
        integrate_vectors(dst, src);
        break;
    default:
        goto destroy;
    }
    return;
destroy:
    object_destroy_and_unlink((char *)effect);
}

/* manual: emit ten radial particles, preserving allocation failures and per-particle masks. */
void effect_spawn_bouncing_particles(char *parent, int kind);

/* manual: settle falling debris, spawn an impact effect, then scale it away before deletion. */
void effect_tick_falling_impact_particle(char *e);
