/* @unit 0c12e7d0-0c12ebe4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
/* Effect objects and callbacks around 0c12e584. Offsets are shared with the
 * actor/model layouts; unnamed tables retain their original addresses. */
typedef struct {
    signed char visible;
    char pad01[19];
    float alpha;
    char pad24[92];
    float y_offset;
    char pad120[8];
    int roll;
    Vec3 scale;
} Model;
typedef struct Effect Effect;
struct Effect {
    signed char kind, player;
    short flags;
    void (*update)(Effect *);
    char pad08[8];
    Effect *owner;
    signed char state, phase;
    char pad16[5];
    signed char variant;
    short timer, duration, life;
    char pad22[6];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale, velocity, acceleration;
    char pad64[64];
    void *follow;
    char draw, blend;
    short padAA;
    short mask;
    char padAE[18];
    int modelCount;
    Model *models[5];
    char pad216[82];
    short collision_mask, pad300, collision_depth;
};
#define BYTE(p, o) (*(signed char *)((char *)(p) + (o)))
#define WORD(p, o) (*(short *)((char *)(p) + (o)))
#define INT(p, o) (*(int *)((char *)(p) + (o)))
#define FLOAT(p, o) (*(float *)((char *)(p) + (o)))
#define PTR(p, o) (*(void **)((char *)(p) + (o)))
extern GamePlayer player_table[];
extern int player_effect_model_banks[];
extern float stage_fall_out_y;
#define PLAYERS player_table
#define RESOURCES player_effect_model_banks

/* Callback slots hold executable addresses, including callbacks defined below. */
extern Effect *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(Effect *);
extern int model_bank_bind_single_part(void *, int, int, int);
extern int model_bank_bind_part_origin(void *, int, int, int);
extern void matrix_extract_origin_thunk(void *, void *);
extern void player_voice_play(Effect *, int);
extern int actor_update_animation_flags(Effect *);
extern void actor_select_player_animation(Effect *, int);
extern void collision_body_config_set(Effect *, int, int, int, int, int, int, int);
extern const float effect_falling_model_scales[];
extern const int effect_falling_model_spins[];
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
void effect_tick_falling_models(Effect *);
void actor_model_envelope_tick(Effect *);
void effect_update_mirrored_anchor_models(Effect *);
void effect_tick_charged_projectile(Effect *);

/* manual: initializes five models with distinct offsets, scales and a variant-dependent timer. */
void effect_spawn_falling_models(Effect *owner, signed char variant);

/* manual: selects a model/scale record and the starting timer for nine effect variants. */
void actor_model_envelope_spawn(Effect *owner, signed char variant);

/* manual: initializes a pair of spinning models and attaches their transform to the owner. */
extern void effect_spawn_mirrored_anchor_models(Effect *owner, signed char variant);

/* manual: reproduces the grow, wait and shrink phases of the paired model effect. */
void effect_update_mirrored_anchor_models(Effect *e);

/* manual: creates an expanding projectile effect with variant-specific position and rotation. */
extern void effect_spawn_variant_projectile(Effect *owner, signed char variant);

/* manual: follows the four timed expansion and flight states, including owner cancellation. */


extern void actor_model_envelope_follow_owner_xz(Effect *);
extern void actor_model_envelope_follow_player_node(Effect *);

/* manual: nine animation variants share timed fades, pulses, rotation and cancellation. */
void actor_model_envelope_tick(Effect *e);

extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern float vector3_length(Vec3 *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void player_voice_play_at(Effect *, int, Vec3 *);
extern int collision_body_rising(Effect *);
extern void effect_spawn_four_part_envelope(Effect *, int);

/* manual: tracks the owner, launches a falling multi-model effect and checks its impact. */
void effect_tick_falling_models(Effect *e)
{
    Effect *owner = e->owner;
    Vec3 target, delta;
    float length;
    Model *m;
    switch (e->state) {
    case 0:
        if (!(signed char)actor_update_animation_flags((Effect *)&PLAYERS[e->player])) {
            if (e->timer < 10 && e->life == 0) {
                target = *(Vec3 *)((char *)owner + 0x380c);
                target.y += 100;
                vector3_subtract(&delta, &target, &PLAYERS[e->player].position);
                delta.y = 0;
                length = vector3_length(&delta);
                if (!(length > 1000))
                    e->position = target;
                else {
                    delta.x = (delta.x / length) * 1000;
                    delta.z = (delta.z / length) * 1000;
                    vector3_add(&e->position, &PLAYERS[e->player].position, &delta);
                    e->position.y = target.y;
                }
                e->position.x += math_sin_angle16(e->variant * 30492) * 100.0f;
                e->position.z += math_cos_angle16(e->variant * 30492) * 100.0f;
                e->position.y += 1000;
                e->life = 1;
            }
            if (--e->timer < 0) {
                e->timer = 180;
                e->draw = 1;
                player_voice_play_at((Effect *)&PLAYERS[e->player], 35, &e->position);
                e->state++;
            }
        }
        if (PLAYERS[e->player].action != 26)
            e->state = -1;
        break;
    case 1:
        e->velocity.y += e->acceleration.y;
        e->position.y += e->velocity.y;
        {
            int frame = e->timer;
            m = e->models[1];
            m->scale.x = m->scale.y = m->scale.z = effect_falling_model_scales[frame & 3];
        }
        e->models[1]->roll += 8192;
        e->models[2]->scale.x += 0.25f;
        e->models[2]->scale.y += 0.25f;
        e->models[2]->scale.z += 0.25f;
        e->models[2]->roll += 8192;
        e->models[2]->y_offset += 20;
        if (--e->duration == 0) {
            e->duration = 10;
            e->models[2]->scale.x = 0.0f;
            e->models[2]->scale.y = 0.0f;
            e->models[2]->scale.z = 0.0f;
            e->models[2]->y_offset += 0.0f;
        }
        e->models[3]->scale.z += 0.03f;
        if (--e->timer == 0) {
            e->state = 4;
            break;
        }
        if (e->position.y > FLOAT(owner, 0x3810) + 0.0f) {
            e->collision_mask = 0;
            e->collision_depth = 0;
        } else {
            e->collision_mask = ~(1 << e->player);
            e->collision_depth = -16;
        }
        if (collision_body_rising(e)) {
            e->models[1]->visible = 0;
            e->models[2]->visible = 0;
            e->collision_mask = 0;
            e->collision_depth = 0;
            effect_spawn_four_part_envelope(e, 0);
            e->timer = 8;
            e->state = -1;
        } else if (stage_fall_out_y - 500.0f > e->position.y)
            object_destroy_and_unlink(e);
        break;
    case 2: {
        int frame = e->timer;
        e->rotation.y += effect_falling_model_spins[frame & 15];
        e->rotation.y &= 65535;
    }
        e->models[3]->alpha = (float)e->timer / 8.0f;
        if (--e->timer == 0) {
            e->models[3]->visible = 0;
            e->timer = 10;
            e->state++;
        }
        break;
    case 3:
        if (!((e->models[0]->alpha = (float)e->timer / 8.0f) > 0.0f)) {
            e->models[0]->alpha = 0;
            e->models[0]->visible = 0;
            e->state++;
        }
        e->timer--;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
