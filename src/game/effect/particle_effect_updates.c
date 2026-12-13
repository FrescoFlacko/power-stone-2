/* @unit 0c15b5b4-0c15b91c @fill 00 */
#include "ps2_stage_camera.h"
#include "ps2_math.h"
typedef unsigned char Object;
void object_destroy_and_unlink(void *);
extern int rand(void);
extern float math_sin_angle16(int);
extern void vector3_normalize_in_place(Vec3 *);
#define B(p, o) (*(signed char *)((Object *)(p) + (o)))
#define F(p, o) (*(float *)((Object *)(p) + (o)))
#define I(p, o) (*(int *)((Object *)(p) + (o)))
#define P(p, o) (*(Object **)((Object *)(p) + (o)))
#define W(p, o) (*(short *)((Object *)(p) + (o)))
#define V(p, o) (*(Vec3 *)((Object *)(p) + (o)))

typedef struct {
    unsigned char visible;
    char reserved1[23];
    Vec3 velocity;
    char reserved36[72];
    Vec3 position;
    int reserved120;
    unsigned int angle;
    int variation;
} ParticleModel;

typedef struct {
    char reserved0[16];
    Object *owner;
    signed char phase;
    char reserved21[7];
    short timer;
    char reserved30[10];
    float pos_x, floor, pos_z;
    char reserved52[12];
    float scale_x, scale_y, scale_z;
    char reserved76[92];
    unsigned char active;
    char reserved169[3];
    unsigned short flags;
    char reserved174[2];
    float alpha;
    char reserved180[16];
    ParticleModel *model[3];
} ParticleEffect;

void particle_effect_tick_bouncing_fragments(ParticleEffect *effect)
{
    unsigned int i, limit;
    ParticleModel *model;
    switch (effect->phase) {
    case 0: {
        float gravity;
        register float bounce;
        if ((--effect->timer) == 0) {
            ++effect->phase;
            return;
        }
        gravity = -1.2f;
        bounce = -1.0f;
        limit = sizeof effect->model;
        i = 0;
        do {
            model = *((ParticleModel **)(((char *)(&effect->model)) + i));
            model->position.x += model->velocity.x;
            model->position.y += model->velocity.y;
            model->position.z += model->velocity.z;
            if (((model->velocity.y += gravity) < 0.0f) && (!(model->position.y > effect->floor)))
                model->velocity.y *= bounce;
            model->angle += 0x1800;
        } while ((i += 4) < limit);
        break;
    }
    case 1:
        object_destroy_and_unlink(effect);
        break;
    }
}

void particle_effect_tick_falling_fragments(ParticleEffect *effect)
{
    register unsigned long index;
    register ParticleModel *model;
    switch (effect->phase) {
    case 0:
        if ((++effect->timer) > 60) {
            ++effect->phase;
            return;
        }
        index = 0;
        do {
            model = *((ParticleModel **)(((char *)(&effect->model)) + index));
            if (model->visible) {
                model->position.x += model->velocity.x;
                model->position.z += model->velocity.y;
                model->position.y += model->velocity.z;
                if (((model->velocity.z += -1.0f) < 0.0f) && (model->position.y < effect->floor))
                    model->visible = 0;
                model->variation += rand() % 16384;
            }
        } while ((index += 4) < 12u);
        break;
    case 1:
        object_destroy_and_unlink(effect);
        return;
    }
}

typedef struct {
    char reserved0;
    signed char slot;
    char reserved2[20];
    signed char phase;
    char reserved23[17];
    Vec3 position;
    char reserved52[14049];
    signed char action;
    char reserved14102[35];
    signed char animation;
    char reserved14138[82];
    float size;
} ParticleOwner;

extern PlayerAimTarget player_aim_targets[];
#define target_records player_aim_targets

void particle_effect_tick_target_pulse(ParticleEffect *effect)
{
    ParticleOwner *owner;
    Vec3 delta;
    switch (effect->phase) {
    case 0:
        effect->active = 1;
        ++effect->phase;
    case 1:
        owner = (ParticleOwner *)effect->owner;
        delta = target_records[owner->slot].position;
        delta.x -= owner->position.x;
        delta.y -= owner->position.y;
        delta.z -= owner->position.z;
        vector3_normalize_in_place(&delta);
        effect->pos_x = owner->position.x + ((delta.x * owner->size) * 150.0f);
        effect->pos_z = owner->position.z + ((delta.z * owner->size) * 150.0f);
        effect->floor = owner->position.y + ((delta.y * owner->size) * 150.0f);
        effect->timer += 5;
        effect->scale_x =
            (effect->scale_y =
                 (effect->scale_z =
                      (math_sin_angle16((int)((((float)effect->timer) * 65536.0f) / 360.0f)) *
                       0.1f) +
                      (owner->size * 1.5f)));
        if (((owner->action == 32) && (owner->animation == 26)) && (owner->phase == 2))
            break;
        effect->timer = 10;
        effect->flags |= 1024;
        effect->alpha = 1.0f;
        ++effect->phase;
        break;
    case 2:
        effect->alpha *= 0.9f;
        effect->scale_y = (effect->scale_z = (effect->scale_x *= 1.04f));
        if ((--effect->timer) == 0)
            ++effect->phase;
        break;
    case 3:
        object_destroy_and_unlink(effect);
        break;
    }
}
