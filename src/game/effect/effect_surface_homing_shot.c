/* @unit 0c14349c-0c143814 @fill 00 -extra=a=400 */
#include "ps2_math.h"
extern int effect_surface_homing_shot_hand_parts[];
/* Homing shot. Callers of both functions leave r0 unused, so both are void. */

extern Vec3 effect_surface_homing_shot_offsets[];

extern int model_bank_get_part_count(int kind, int resource);
extern int object_create_with_initializer(int kind, int flags, int arg);
extern int model_bank_bind_object_parts(int obj, int kind, int resource);
extern void vec3_transform_vector_with_matrix(int dst, int src);
extern float vector3_normalize_and_get_length(int v);
extern void vec3_scale_components(int v, float x, float y, float z);
extern void actor_select_player_animation(int obj, int kind);
extern void collision_body_config_set(int obj, signed char a, signed char b, signed char c, short d,
                                      short mask, short e, short f);
extern void smoke_puff_spawn_rgb_single(int pos, float a, float b, float c, float d);
extern void vector3_subtract(int out, int a, int b);
extern float math_signed_sqrt(float v);
extern int math_atan2_angle16(float x, float z);
extern int math_atan_angle16(float v);
extern float vector3_dot_product(int a, int b);
extern void player_sfx_play_at(int owner, int id, int pos);
extern void vector3_add(int dst, int src, int vel);
extern void object_destroy_and_unlink(int obj);
extern int player_effect_model_banks[];

struct ShotObject;
void effect_surface_homing_shot_tick(struct ShotObject *self);

typedef struct {
    char pad0[6];
    short mask;
    char pad8[32];
    Vec3 anchor;
    char pad52[80];
    Vec3 scale;
} ShotPart;

typedef struct ShotObject {
    char pad0;
    signed char player;
    char pad2[2];
    void (*update)(struct ShotObject *);
    char pad8[8];
    struct ShotObject *owner;
    signed char state;
    char pad21[7];
    short timer, phase_timer;
    char pad32[8];
    Vec3 position;
    int pitch, yaw;
    char pad60[4];
    Vec3 scale;
    Vec3 velocity;
    char pad88[81];
    signed char priority;
    char pad170[2];
    short mask;
    char pad174[18];
    int part_count;
    ShotPart *parts[2];
    char pad204[101];
    signed char wall_hit, floor_hit;
    char pad307[69];
    Vec3 surface_normal;
    char pad388[640];
    int surface_hit;
    char pad1032[20];
    Vec3 previous_position;
} ShotObject;

/* Resource is player_effect_model_banks indexed by the parent's signed byte at +1. */
void effect_surface_homing_shot_spawn(ShotObject *parent, int flags, int kind, Vec3 *velocity)
{
    int resource;
    ShotObject *obj;
    int i;
    ShotPart *part;
    int aim;

    flags &= 1;
    resource = player_effect_model_banks[parent->player];
    resource = model_bank_get_part_count(6, resource);
    if (kind >= 0)
        obj = (ShotObject *)object_create_with_initializer(1, 0, resource);
    else
        obj = (ShotObject *)object_create_with_initializer(5, 0, resource);
    if (obj == 0)
        return;
    model_bank_bind_object_parts((int)obj, 6, player_effect_model_banks[parent->player]);
    i = 0;
    while (i < obj->part_count) {
        part = obj->parts[i];
        part->mask = 31;
        ++i;
        part->scale.z = part->scale.x = part->scale.y = 1.0f;
    }
    obj->update = effect_surface_homing_shot_tick;
    obj->player = parent->player;
    obj->mask = 31;
    obj->priority = 33;
    obj->owner = parent;
    obj->scale.z = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.x = 1.0f;
    vec3_transform_vector_with_matrix(
        (obj->position = effect_surface_homing_shot_offsets[flags], (int)&obj->position),
        (int)&parent->parts[effect_surface_homing_shot_hand_parts[flags]]->anchor);
    obj->velocity = *velocity;
    vector3_normalize_and_get_length((int)&obj->velocity);
    vec3_scale_components((int)&obj->velocity, 40.0f, 40.0f, 40.0f);
    if (kind >= 0) {
        actor_select_player_animation((int)obj, kind);
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        collision_body_config_set((int)obj, 1, 64, 0, 256, (short)~(1 << obj->player), 0, 240);
    }
    obj->timer = 60;
}

/* Phase 0 falls into the steering step. Any other phase returns. */
void effect_surface_homing_shot_tick(ShotObject *self)
{
    Vec3 d;
    Vec3 b;
    float len;
    Vec3 *previous = &self->previous_position;

    switch (self->state) {
    default:
        return;
    case 0:
        ++self->state;
        self->pad88[80] = 1;
        smoke_puff_spawn_rgb_single((int)&self->position, 1.0f, 1.0f, 1.0f, 1.0f);
        self->parts[1]->scale.z = 0.0f;
        self->phase_timer = 0;
        *previous = self->position;
        /* falls through */
    case 1:;
    }
    vector3_subtract((int)&d, (int)&self->position, (int)previous);
    len = math_signed_sqrt(d.x * d.x + d.z * d.z);
    self->yaw = math_atan2_angle16(d.x, d.z);
    if (len == 0.0f)
        len = 1e-05f;
    self->pitch = math_atan_angle16(-d.y / len);
    *previous = self->position;
    if (self->wall_hit == 0 && self->floor_hit == 0) {
        if (self->surface_hit != 0) {
            d = self->surface_normal;
            if (vector3_normalize_and_get_length((int)&d) != 0.0f) {
                b = self->velocity;
                if (vector3_normalize_and_get_length((int)&b) != 0.0f &&
                    -0.087156f > vector3_dot_product((int)&d, (int)&b)) {
                    player_sfx_play_at(self->player, 75, (int)&self->position);
                    goto impact;
                }
            }
        }
    } else {
    impact:
        smoke_puff_spawn_rgb_single((int)&self->position, 1.0f, 1.0f, 1.0f, 1.0f);
        object_destroy_and_unlink((int)self);
        return;
    }
    if (++self->phase_timer <= 10) {
        self->parts[1]->scale.z += 0.1f;
    }
    if (--self->timer <= 0) {
        object_destroy_and_unlink((int)self);
        return;
    }
    vector3_add((int)&self->position, (int)&self->position, (int)&self->velocity);
}
