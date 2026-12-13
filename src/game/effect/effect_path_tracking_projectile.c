/* @unit 0c162dac-0c162fd0 @fill 00 */
#include "ps2_math.h"

/* A projectile that remembers its previous position to track its flight direction. */
typedef struct {
    char pad0[116];
    float speed;
    char pad120[20];
    float acceleration;
} ShotModel;
typedef struct {
    char pad0[1];
    signed char player;
    char pad2[2];
    void (*update)(char *);
    char pad8[12];
    signed char phase;
    char pad21[7];
    short lifetime;
    short ticks;
    char pad32[8];
    Vec3 position;
    int pitch;
    int yaw;
    char pad60[16];
    Vec3 velocity;
    char pad88[80];
    signed char active;
    char pad169[31];
    ShotModel *model;
    char pad204[101];
    signed char hit_a, hit_b;
    char pad307[69];
    Vec3 contact;
    char pad388[640];
    int contact_active;
    char pad1032[20];
    Vec3 previous;
} ShotObject;

extern void smoke_puff_spawn_rgb_single(void *, float, float, float, float);
extern float math_signed_sqrt(float);
extern int math_atan2_angle16(float, float);
extern int math_atan_angle16(float);

extern void player_sfx_play(int, int);
extern void object_destroy_and_unlink(char *);
extern void vector3_add(void *, void *, void *);
extern void vector3_subtract(void *, void *, void *);
extern float vector3_normalize_and_get_length(void *);
extern float vector3_dot_product(void *, void *);

void effect_tick_path_tracking_shot(char *p)
{
    ShotObject *s = (ShotObject *)p;
    Vec3 *previous = &s->previous;
    Vec3 d, v;
    float len;
    switch (s->phase) {
    case 0:
        ++s->phase;
        s->active = 1;
        smoke_puff_spawn_rgb_single(&s->position, 1.0f, 1.0f, 1.0f, 1.0f);
        s->model->speed = -5.5f;
        s->model->acceleration = 0.0f;
        *previous = s->position;
        vector3_subtract(previous, previous, &s->velocity);
    case 1:
        vector3_subtract(&d, &s->position, previous);
        {
            float dx = d.x, dz = d.z;
            len = math_signed_sqrt(d.x * dx + dz * dz);
        }
        s->yaw = math_atan2_angle16(d.x, d.z);
        if (len == 0.0f)
            len = 1e-5f;
        s->pitch = math_atan_angle16(-d.y / len);
        *previous = s->position;
        if (s->hit_a == 0 && s->hit_b == 0) {
            if (s->contact_active) {
                d = s->contact;
                if (vector3_normalize_and_get_length(&d) != 0.0f) {
                    v = s->velocity;
                    if (vector3_normalize_and_get_length(&v) != 0.0f) {
                        if (vector3_dot_product(&d, &v) < -0.087156f) {
                            player_sfx_play(s->player, 75);
                            goto burst;
                        }
                    }
                }
            }
            goto update;
        }
    burst:
        smoke_puff_spawn_rgb_single(&s->position, 1.0f, 1.0f, 1.0f, 1.0f);
        goto kill;
    update:
        if (++s->ticks <= 10)
            s->model->acceleration += 0.2f;
        if (--s->lifetime <= 0) {
        kill:
            object_destroy_and_unlink((char *)s);
            return;
        }
        vector3_add(&s->position, &s->position, &s->velocity);
        return;
    }
}

/* The two variants use different entries in the projectile definition table. */
typedef struct EffectDef EffectDef;
extern ShotObject *effect_launch_configured_projectile(int, const Vec3 *, const int *,
                                                       const EffectDef *);
extern char effect_puff_projectile_defs[];

void effect_spawn_path_tracking_shot(int player, const Vec3 *position, const int *angles,
                                     int variant)
{
    const char *definitions = effect_puff_projectile_defs;
    ShotObject *shot;
    if (variant == 0)
        shot = effect_launch_configured_projectile(player, position, angles,
                                                   (const EffectDef *)definitions);
    else
        shot = effect_launch_configured_projectile(player, position, angles,
                                                   (const EffectDef *)(definitions + 100));
    if (shot == 0)
        return;
    shot->update = effect_tick_path_tracking_shot;
    shot->lifetime = 90;
}
