/* @unit 0c16de9c-0c16e178 @fill 00 */
#include "ps2_math.h"
typedef Vec3 Vector;
typedef struct {
    signed char state;
    char reserved[5];
    short animation;
    char pad8[120];
    int direction;
    Vector scale;
} EffectModel;
typedef struct Particle Particle;
struct Particle {
    signed char tag, player;
    char pad2[2];
    void (*update)(Particle *);
    char pad8[12];
    signed char phase;
    char pad21[7];
    short lifetime, timer, frame_ticks;
    char pad34[6];
    Vector position;
    char pad52[12];
    Vector scale, offset;
    char pad88[80];
    signed char visible, layer;
    char pad170[2];
    short priority;
    char pad174[22];
    EffectModel *model;
};

extern int model_bank_bind_part_origin(EffectModel *, int, int, int);
extern void object_destroy_and_unlink(void *);
extern int rand(void);
extern int model_bank_get_part_count(int resource, int source);
extern Particle *object_create_with_initializer(int kind, int flags, int count);
extern int model_bank_bind_single_part(EffectModel *, int, int, int);
extern void actor_select_default_animation(Particle *, int);
extern int item_apply_model_and_clear_masks(Particle *, int);
extern void audio_play_flat_effect(int);
extern void smoke_puff_spawn_colored_single(int player, Vector *position);
extern void smoke_puff_spawn_rgb_single(Vector *position, float, float, float, float);
extern int effect_model_bank;

void effect_particle_frame_tick(Particle *particle)
{
    switch (particle->phase) {
    case 0:
        if (--particle->frame_ticks <= 0) {
            particle->frame_ticks = 4;
            particle->timer++;
            if (particle->timer >= 3) {
                particle->phase++;
                return;
            }
            {
                int frame = particle->timer;
                EffectModel *model = particle->model;
                model_bank_bind_part_origin(model, frame, 40, effect_model_bank);
                return;
            }
        }
        break;
    case 1:
        object_destroy_and_unlink(particle);
        break;
    }
}

void effect_spawn_timed_particle(Particle *owner, Vector *position)
{
    Particle *particle;
    int count = model_bank_get_part_count(40, effect_model_bank);

    if (count == 0)
        return;
    if ((particle = object_create_with_initializer(1, 0, 1)) == 0)
        return;
    model_bank_bind_single_part(particle->model, 0, 40, effect_model_bank);
    particle->player = -1;
    particle->update = effect_particle_frame_tick;
    particle->position = *position;
    particle->scale.x = particle->scale.y = particle->scale.z = 1.0f;
    particle->visible = 1;
    particle->priority = 15;
    particle->layer = 33;
    particle->model->state = 1;
    particle->model->animation = 47;
    particle->model->scale.x = particle->model->scale.y = particle->model->scale.z = 1.0f;
    particle->model->direction = (int)((float)(rand() % 360) * 65536.0f / 360.0f);
    actor_select_default_animation(particle, 42);
    item_apply_model_and_clear_masks(particle, 53);
    audio_play_flat_effect(108);
}

void effect_particle_emitter_tick(Particle *particle)
{
    Vector position;

    switch (particle->phase) {
    case 0:
        if (--particle->timer == 0) {
            position.x = particle->position.x + (float)(rand() % 200 - 100);
            position.y = particle->position.y + (float)(rand() % 200 - 100);
            position.z = particle->position.z + (float)(rand() % 200 - 100);
            effect_spawn_timed_particle(particle, &position);
            smoke_puff_spawn_colored_single(particle->player, &position);
            smoke_puff_spawn_rgb_single(&position, 1.0f, 1.0f, 1.0f, 1.0f);
            particle->timer = rand() % 6 + 3;
        }
        if (--particle->lifetime <= 0)
            particle->phase++;
        break;
    case 1:
        object_destroy_and_unlink(particle);
        break;
    }
}

void effect_spawn_particle_emitter(Particle *source)
{
    Particle *particle;

    if ((particle = object_create_with_initializer(1, 0, 0)) != 0) {
        particle->update = effect_particle_emitter_tick;
        particle->position = source->position;
        particle->position.x += particle->offset.x;
        particle->position.y += particle->offset.y;
        particle->position.z += particle->offset.z;
        particle->lifetime = 100;
        particle->timer = 1;
    }
}
